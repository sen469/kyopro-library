import subprocess
import sys
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


class ExpanderTest(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.source = Path(temp.name) / "main.cpp"

    def expand(self, code, *args):
        self.source.write_text(code)
        return subprocess.check_output(
            [sys.executable, ROOT / "expander.py", self.source, *args],
            cwd=self.source.parent, text=True,
        )

    def test_standalone(self):
        result = self.expand('''#include "all"
using namespace kyopro;
// union_find
const char* msg = "segtree";
using mint = modint998244353;
int main() { fenwick_tree<mint> fw(5); fw.add(0, 1); }
''')
        via_make = subprocess.check_output(
            ["make", "expand", "P=" + str(self.source.with_suffix(""))], cwd=ROOT, text=True
        )
        self.assertEqual(result, via_make)
        self.assertEqual(result.count("// begin: kyopro/"), 3)
        for name in ("modint", "math", "fenwick_tree"):
            self.assertIn("// begin: kyopro/" + name + ".hpp", result)
        self.assertNotIn("// begin: atcoder/", result)

    def test_setup_and_update(self):
        work = self.source.parent / "contest dir"
        for attempt in range(2):
            subprocess.run([ROOT / "setup.sh", work], check=True, stdout=subprocess.PIPE)
            self.assertTrue((work / "lib").is_symlink())
            self.assertEqual((work / "lib").resolve(), ROOT / "lib")
            for name in ("rantes.sh", "expander.py"):
                self.assertFalse((work / name).is_symlink())
                self.assertEqual((work / name).read_bytes(), (ROOT / "tool" / name).read_bytes())
            if not attempt:
                for name in ("rantes.sh", "expander.py"):
                    (work / name).write_text("old")
                (work / "ans.cpp").write_text("int main() {}")
                (work / "generate.py").write_text("print(1)")
        self.assertEqual((work / "ans.cpp").read_text(), "int main() {}")
        self.assertEqual((work / "generate.py").read_text(), "print(1)")
        self.source.write_text("#include <all>\nint main() { kyopro::dsu uf(2); }\n")
        result = subprocess.check_output([sys.executable, work / "expander.py", self.source],
                                         cwd=self.source.parent, text=True)
        self.assertIn("// begin: kyopro/dsu.hpp", result)
        self.assertNotIn("// begin: atcoder/", result)
        subprocess.run([work / "rantes.sh", self.source, "ans.cpp", "1"], cwd=work,
                       stdout=subprocess.PIPE, check=True)

    def test_explicit_and_alias(self):
        result = self.expand('''#include <all>
#include "kyopro/trie.hpp"
namespace k = kyopro;
int main() { atcoder::dsu uf(3); return k::ipow(2, 3); }
''')
        self.assertIn("// begin: atcoder/dsu", result)
        self.assertNotIn("// begin: kyopro/dsu", result)
        self.assertIn("// begin: kyopro/trie.hpp", result)
        self.assertIn("// begin: kyopro/math.hpp", result)

    def test_empty_and_full(self):
        code = "#include <all>\nusing namespace kyopro;\nint main() {}\n"
        self.assertNotIn("// begin: kyopro/", self.expand(code))
        self.assertIn("// begin: atcoder/all", self.expand(code, "--full"))

    def test_fallback(self):
        result = self.expand('''#include <all>
#define JOIN(x,y) x##y
int main() { kyopro::JOIN(fenwick_,tree)<int> fw(3); }
''')
        self.assertIn("// begin: atcoder/all", result)
        subprocess.run(["g++", "-std=c++20", "-x", "c++", "-fsyntax-only", "-"],
                       input=result, text=True, check=True)


if __name__ == "__main__":
    unittest.main()
