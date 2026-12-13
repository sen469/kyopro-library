#!/usr/bin/env python3

import argparse
import re
import subprocess
import sys
from logging import basicConfig
from pathlib import Path
from typing import Optional


# ライブラリ探索先。複数ある場合は1行ずつ追加する。
LIBRARY_PATHS = [
    Path("~/kyopro-library/lib"),
    # Path("/path/to/another-library"),
    # Path("/path/with spaces/library"),
]

INCLUDE_RE = re.compile(r'^(\s*)#\s*include\s*([<"])([^>"]+)([>"])\s*(?://.*)?$')


# Ignore comments and literals, including raw strings, when looking for names.
NON_CODE = re.compile(
    r'//[^\n]*|/\*.*?\*/|R"([^\s()\\]{0,16})\(.*?\)\1"|'
    r'"(?:\\.|[^"\\])*"|(?<!\w)\'(?:\\.|[^\'\\])*\'', re.S
)


def public_names(header: Path) -> set[str]:
    """Index namespace-level declarations in the library's header style."""
    names = set()
    private = False
    for line in header.read_text().splitlines():
        if line.startswith("namespace internal {"):
            private = True
        if line.startswith("}  // namespace internal"):
            private = False
        if private or not line or line[0].isspace():
            continue
        line = re.sub(r"^template\s*<.*>\s+(?=struct |class |using )", "", line)
        decl = re.match(r"(?:class|struct|enum class|using|namespace)\s+(\w+)", line)
        if decl and decl[1] == "geometry":
            # Its nested names (line, distance, ...) are not in kyopro directly.
            return {"geometry"}
        func = re.match(r"[\w:<>, &*]+\s+(\w+)\s*\(", line)
        if decl and decl[1] not in ("kyopro", "atcoder", "internal"):
            names.add(decl[1])
        elif func and func[1] != "swap":
            names.add(func[1])
    return names


def used_names(code: str, ns: str, imports: set[str]) -> set[str]:
    # Resolve common namespace aliases and distinguish e.g. the two segtrees.
    aliases = {ns}
    for alias, target in re.findall(r"\bnamespace\s+(\w+)\s*=\s*(?:::)?(\w+)\s*;", code):
        if target in aliases:
            aliases.add(alias)
    names = set()
    for qualifier, name in re.findall(r"(?:(\w+)\s*::\s*)?(\w+)", code):
        if qualifier in aliases or (not qualifier and imports & aliases):
            names.add(name)
    return names


def syntax_ok(code: str) -> bool:
    try:
        result = subprocess.run(
            ["g++", "-std=c++20", "-fsyntax-only", "-x", "c++", "-"],
            input=code, text=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
            timeout=15,
        )
        return result.returncode == 0
    except (OSError, subprocess.TimeoutExpired):
        return False


class Expander:
    def __init__(
        self,
        include_dirs: list[Path],
        ignore_paths: Optional[list[Path]] = None,
        github_base_url: Optional[str] = None,
        github_roots: Optional[list[tuple[Path, str]]] = None,
    ):
        self.include_dirs = []
        for include_dir in include_dirs:
            include_dir = include_dir.resolve()
            if include_dir not in self.include_dirs:
                self.include_dirs.append(include_dir)
        self.expanded: set[Path] = set()
        self.selection: Optional[dict[Path, list[str]]] = None
        self.ignore_paths = {p.resolve() for p in ignore_paths} if ignore_paths else set()
        self.github_base_url = github_base_url.rstrip("/") if github_base_url else None
        self.github_roots = []
        for root, prefix in github_roots or []:
            self.github_roots.append((root.resolve(), prefix.strip("/")))

    def is_ignored(self, path: Path) -> bool:
        if path in self.ignore_paths:
            return True
        return any(parent in self.ignore_paths for parent in path.parents)

    def resolve_include(self, include_path: str, current_dir: Path, quoted: bool) -> Optional[Path]:
        candidates = []
        if quoted:
            candidates.append(current_dir / include_path)
        candidates.extend(include_dir / include_path for include_dir in self.include_dirs)

        for candidate in candidates:
            if candidate.is_file():
                return candidate.resolve()
        return None

    def github_url(self, path: Path) -> Optional[str]:
        if not self.github_base_url:
            return None

        for root, prefix in self.github_roots:
            try:
                rel = path.resolve().relative_to(root)
            except ValueError:
                continue

            repo_path = rel.as_posix()
            if prefix:
                repo_path = f"{prefix}/{repo_path}"
            return f"{self.github_base_url}/{repo_path}"

        return None

    def expand(self, source: Path, origname: Optional[str], full: bool) -> str:
        # First expand explicit includes only, so local helper headers count too.
        self.selection = None if full else {}
        lines = self.expand_file(source, origname)
        if not self.selection:
            return "".join(lines)

        code = NON_CODE.sub(" ", "".join(lines))
        imports = set(re.findall(r"\busing\s+namespace\s+(?:::)?(\w+)", code))
        for umbrella in self.selection:
            self.selection[umbrella] = self.select_headers(umbrella, code, imports)
        self.expanded.clear()
        selected = "".join(self.expand_file(source, origname))
        if syntax_ok(selected):
            return selected

        print("expander.py: selection check failed; expanding all headers", file=sys.stderr)
        self.selection = None
        self.expanded.clear()
        return "".join(self.expand_file(source, origname))

    def select_headers(self, umbrella: Path, code: str, imports: set[str]) -> list[str]:
        lines = []
        for ns in ("atcoder", "kyopro"):
            names = used_names(code, ns, imports)
            manifest = umbrella.parent / "atcoder/all" if ns == "atcoder" else umbrella
            if not manifest.is_file():
                continue
            found = False
            for line in manifest.read_text().splitlines(keepends=True):
                match = INCLUDE_RE.match(line.rstrip("\n"))
                if not match or not match[3].startswith(ns + "/"):
                    continue
                header = self.resolve_include(match[3], manifest.parent, match[2] == '"')
                if not header:
                    continue
                if ns == "atcoder" and not header.suffix:
                    header = header.with_suffix(".hpp")
                if header.is_file() and names & public_names(header):
                    lines.append(line.rstrip("\n") + "\n")
                    found = True
            if not found and re.search(r"\b" + ns + r"\b", code):
                lines.append(f"namespace {ns} {{}}\n")
        return lines

    def expand_file(self, path: Path, origname: Optional[str] = None) -> list[str]:
        path = path.resolve()
        result = []
        source_name = origname if origname is not None else str(path)

        if origname is not None:
            result.append(f'#line 1 "{source_name}"\n')

        lines = path.read_text().splitlines(keepends=True)
        if (self.selection is not None and path.name == "all"
                and (path.parent / "kyopro").is_dir()
                and any('kyopro/' in line for line in lines)):
            lines = self.selection.setdefault(path, [])
        for lineno, line in enumerate(lines, 1):
            match = INCLUDE_RE.match(line.rstrip("\n"))
            if not match:
                result.append(line)
                continue

            opener = match.group(2)
            closer = match.group(4)
            if (opener == "<" and closer != ">") or (opener == '"' and closer != '"'):
                result.append(line)
                continue

            include_path = match.group(3)
            resolved = self.resolve_include(include_path, path.parent, opener == '"')

            if resolved is None or self.is_ignored(resolved):
                result.append(line)
                continue

            if resolved in self.expanded:
                continue

            self.expanded.add(resolved)
            url = self.github_url(resolved)
            if url:
                result.append(f"// begin: {include_path} ({url})\n")
            else:
                result.append(f"// begin: {include_path}\n")
            result.extend(self.expand_file(resolved, str(resolved) if origname is not None else None))
            if result and not result[-1].endswith("\n"):
                result[-1] += "\n"
            result.append(f"// end: {include_path}\n")
            if origname is not None:
                result.append(f'#line {lineno + 1} "{source_name}"\n')

        return result


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Expand kyopro-library and bundled ACL includes for submission."
    )
    parser.add_argument("source", type=Path, help="source file")
    parser.add_argument("--full", action="store_true", help="expand all headers without selection")
    parser.add_argument(
        "-c",
        "--console",
        action="store_true",
        help="print expanded source to console",
    )
    parser.add_argument(
        "-o",
        "--output",
        type=Path,
        help="output file (default: stdout)",
    )
    parser.add_argument(
        "--lib", "-I", "--library-dir",
        action="append",
        type=Path,
        help="additional include path. This option can be specified multiple times",
    )
    parser.add_argument(
        "--ignore",
        action="append",
        type=Path,
        help="ignore specific file from expansion. This option can be specified multiple times",
    )
    parser.add_argument(
        "--origname",
        help="report line numbers from the original source file in GCC/Clang error messages",
    )
    parser.add_argument(
        "--github-base",
        default="https://github.com/sen469/kyopro-library/blob/main",
        help="base URL used in expanded include comments. Set empty string to disable",
    )
    return parser.parse_args()


def main() -> int:
    basicConfig(
        format="%(asctime)s [%(levelname)s] %(message)s",
        datefmt="%H:%M:%S",
        level="INFO",
    )

    args = parse_args()
    source = args.source.resolve()

    if not source.is_file():
        print(f"expander.py: source file not found: {source}", file=sys.stderr)
        return 1

    script_dir = Path(__file__).resolve().parent
    local_lib = script_dir / "lib"
    if not local_lib.is_dir() and script_dir.name == "tool":
        local_lib = script_dir.parent / "lib"
    paths = [*(args.lib or []), local_lib, *LIBRARY_PATHS, Path.cwd() / "lib", source.parent / "lib"]
    library_dirs = list(dict.fromkeys(p.expanduser().resolve() for p in paths
                                      if p.expanduser().is_dir()))
    for directory in args.lib or []:
        if not directory.is_dir():
            print(f"expander.py: library directory not found: {directory}", file=sys.stderr)
            return 1

    # カレントディレクトリと指定した全ライブラリを探索する。
    include_dirs = [*library_dirs, Path.cwd(), source.parent]
    ignore_paths = list(args.ignore or [])
    ignore_paths.extend(directory / "debug" for directory in library_dirs
                        if (directory / "debug").is_dir())

    github_base_url = args.github_base or None
    # 他のライブラリにkyopro-libraryのURLを誤って付けない。
    github_roots = [(directory, "lib") for directory in library_dirs
                    if (directory / "kyopro").is_dir() and (directory / "atcoder").is_dir()]
    expander = Expander(include_dirs, ignore_paths, github_base_url, github_roots)
    expanded = expander.expand(source, args.origname, args.full)

    if args.console or args.output is None:
        print(expanded, end="")
    else:
        args.output.write_text(expanded)

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
