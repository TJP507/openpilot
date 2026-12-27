SHELL := /bin/bash

# TylerPilot fork CI helpers (STANDARD §5).

.PHONY: help act act-clean lint unit tylerpilot webdashcam

help: ## Show available targets
	@grep -E '^[a-zA-Z_-]+:.*?## ' $(MAKEFILE_LIST) | awk 'BEGIN{FS=":.*?## "};{printf "  \033[36m%-14s\033[0m %s\n", $$1, $$2}'

act-clean: ## Reap orphaned act containers from previous runs
	@ids=$$(docker ps -aq --filter "name=act-" || true); \
	if [ -n "$$ids" ]; then docker rm -f $$ids >/dev/null; fi

act: act-clean ## Run the CI workflow locally with act
	act pull_request -W .github/workflows/ci.yml

lint: ## ruff + codespell over the fork dirs
	ruff check openpilot/sunnypilot openpilot/selfdrive/ui/sunnypilot
	codespell openpilot/sunnypilot openpilot/selfdrive/ui/sunnypilot --ignore-words=.codespellignore

unit: ## Build-free pure-Python unit subset
	pytest -o addopts="" --confcutdir=openpilot/sunnypilot -m "not slow and not tici" \
	  openpilot/sunnypilot/common/tests/test_version_scheme.py \
	  openpilot/sunnypilot/system/tests/test_modem_format.py

tylerpilot: ## Run the TylerPilot unit tests
	pytest -o addopts="" --confcutdir=openpilot/sunnypilot openpilot/sunnypilot/tylerpilot/tests

webdashcam: ## Run the web dash cam unit tests
	pytest -o addopts="" --confcutdir=openpilot/sunnypilot -m "not slow and not tici" openpilot/sunnypilot/webdashcam/tests
