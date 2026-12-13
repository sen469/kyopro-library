PYTHON ?= python3
P ?= j

.PHONY: expand
expand:
	@$(PYTHON) expander.py "$(if $(filter %.cpp,$(P)),$(P),$(P).cpp)" --library-dir lib
