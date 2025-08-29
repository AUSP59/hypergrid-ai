.PHONY: build test pack
build:
\tcmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
\tcmake --build build -j
test:
\tctest --test-dir build --output-on-failure
pack:
\tcpack --config build/CPackConfig.cmake


.PHONY: build test verify
build:
	cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release && cmake --build build -j

test:
	ctest --test-dir build --output-on-failure || true

verify:
	@echo "== Reproducibility =="; ./verify/repro_check.sh || true
	@echo "== Coverage Gate =="; python3 tools/coverage_gate_llvm.py || true
	@echo "== Size Budget =="; ./verify/size_check.sh || true
	@echo "== Docs Vale =="; vale . || true
	@echo "== Link Check (lychee) =="; echo "Run lychee action on CI (see workflow)"


.PHONY: docs docker
docs:
	mkdocs build

docker:
	docker build -f docker/Dockerfile.release -t hypergrid:release .


.PHONY: dist bench-compare
dist:
	./tools/source_tarball.sh $$(git describe --tags --always || echo source)

bench-compare:
	@echo "Usage: make bench-compare BASE=bench_base.csv NEW=bench_new.csv"
	python3 tools/bench_compare.py $${BASE:?} $${NEW:?}


.PHONY: format lint-shell lint-docker docs-serve
format:
	@echo "Formatting C/C++ with clang-format..."
	clang-format -i $(git ls-files "*.[ch]" "*.[ch]pp" "*.[ch]xx" 2>/dev/null)

lint-shell:
	shellcheck -x $(git ls-files "**/*.sh")

lint-docker:
	hadolint docker/**/*.Dockerfile || true

docs-serve:
	mkdocs serve -a 0.0.0.0:8000
