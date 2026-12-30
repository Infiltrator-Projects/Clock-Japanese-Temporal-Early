# SPDX-License-Identifier: GPL-3.0-or-later
.DEFAULT_GOAL := all
.DELETE_ON_ERROR:
SHELL := /bin/bash
# Shared metadata tools read these assignments literally.
PROVIDER_REPOSITORY := Clock-Japanese-Temporal-Early
RESOURCE_NAME := Early Edo Japanese Temporal Clock
DEPENDENCIES :=
COMMON_REVISION := d86d4861c71677421f9e2ce2eb9899d02f3164ed
COMMON_VERSION := 1.19.98
PROFILE ?= portable
BUILD_DIR ?= build
OUT := $(BUILD_DIR)
NAME := $(OUT)/$(RESOURCE_NAME).so
empty :=
space := $(empty) $(empty)
MODULE := $(subst $(space),\ ,$(NAME))
HEADERS := $(wildcard src/*.hpp)
OPTIONS := $(OUT)/.compile-options
WARN := -Wall -Wextra -Wpedantic -Werror -Wshadow -Wformat=2
COMMON_OPTS := -fPIC -flto -fvisibility=hidden -fstack-protector-strong -ffunction-sections -fdata-sections
CPP := -std=c++20 -Iinterface $(WARN)
LIB_CPP := $(CPP) -ffp-contract=off -fno-math-errno $(COMMON_OPTS) -ffreestanding -fno-rtti -fno-exceptions -finput-charset=UTF-8 -fexec-charset=UTF-8
LINK := -nostdlib -shared -Wl,--version-script=exports.map,--gc-sections,-z,defs,-z,relro,-z,now
CPU := $(shell uname -m)
ifeq ($(PROFILE),portable)
TUNE := -O2 $(if $(filter x86_64,$(CPU)),-march=x86-64 -mtune=generic)
else ifneq ($(filter native aggressive,$(PROFILE)),)
TUNE := -O3 $(if $(filter x86_64,$(CPU)),-march=native -mtune=native,-mcpu=native)
else
$(error Unknown PROFILE)
endif
PGO_DIR := $(abspath $(OUT)/pgo)
PROFGEN := -fprofile-generate="$(PGO_DIR)"
PROFUSE := -fprofile-use="$(PGO_DIR)" -fprofile-correction -Werror=missing-profile

.PHONY: all common-check force check verify audit-authorities clean deb native-deb release benchmark check-package
all: $(MODULE)
force:
common-check:
	@sha256sum -c --quiet tools/headers.sha256

$(OPTIONS): force | common-check
	@mkdir -p "$(OUT)"
	@printf '%s\n' '$(CC) $(CXX) $(PROFILE) $(LIB_CPP) $(TUNE) $(LINK) $(COMMON_REVISION)' > "$@.new"
	@if cmp -s "$@.new" "$@"; then rm "$@.new"; else mv "$@.new" "$@"; fi

$(OUT)/provider.o: src/provider.cpp $(HEADERS) $(OPTIONS) $(wildcard interface/infiltratr/*.h) Makefile tests/train.cpp
ifeq ($(PROFILE),aggressive)
	rm -rf -- "$(PGO_DIR)"
	mkdir -p "$(PGO_DIR)"
	$(CXX) $(LIB_CPP) $(TUNE) $(PROFGEN) -c "$<" -o "$@"
	$(CXX) $(CPP) -O2 -c tests/train.cpp -o "$(OUT)/train.o"
	$(CXX) -flto $(TUNE) $(PROFGEN) "$(OUT)/train.o" "$@" -o "$(OUT)/train"
	"$(OUT)/train"
	@test -n "$$(find "$(PGO_DIR)" -name '*provider*.gcda' -size +0c -print -quit)"
endif
	$(CXX) $(LIB_CPP) $(TUNE) $(if $(filter aggressive,$(PROFILE)),$(PROFUSE)) -MMD -MP -c "$<" -o "$@"
-include $(OUT)/provider.d

$(MODULE): $(OUT)/provider.o exports.map tools/check-elf.sh Makefile
	$(CXX) $(TUNE) -flto $(if $(filter aggressive,$(PROFILE)),$(PROFUSE)) $(LINK) \
	    "$<" -o "$@"
	bash tools/check-elf.sh "$@"

$(OUT)/clock-contract: tests/clock-contract.cpp $(wildcard tests/*.hpp interface/infiltratr/*.h) $(OPTIONS) Makefile
	$(CXX) $(CPP) -O2 "$<" -ldl -pthread -o "$@"
$(OUT)/benchmark: tests/benchmark.cpp tests/loader.hpp $(OPTIONS) Makefile
	$(CXX) $(CPP) -O2 "$<" -ldl -pthread -o "$@"

.PHONY: verify-installed
verify-installed: $(OUT)/clock-contract
	@test -s "$(TEST_MODULE)"
	bash tools/verify.sh "$(TEST_MODULE)" "$(OUT)/clock-contract"

check verify: $(MODULE) $(OUT)/clock-contract
	bash tools/verify.sh "$(NAME)" "$(OUT)/clock-contract"
audit-authorities: check
	"$(OUT)/clock-contract" "$(abspath $(OUT))/$(RESOURCE_NAME).so" --model
benchmark: $(MODULE) $(OUT)/benchmark
	@test -s "$(BASELINE)" || { echo 'Supply BASELINE=/path/to/original.so' >&2; exit 2; }
	"$(OUT)/benchmark" "$$(realpath "$(BASELINE)")" "$(abspath $(OUT))/$(RESOURCE_NAME).so"
check-package: $(OUT)/clock-contract
	bash tools/check-package.sh "$(PACKAGE)" "$(PROFILE)" "$(OUT)/clock-contract"

deb native-deb release: common-check
deb:
	+bash tools/package.sh portable dist
native-deb:
	+bash tools/package.sh aggressive dist
release:
	+bash tools/release.sh
clean:
	@test -n "$(OUT)" && test "$(abspath $(OUT))" != / && test "$(abspath $(OUT))" != "$(CURDIR)"
	rm -rf -- "$(OUT)"

# Instrument a separate test module. It is never copied into a package.
.PHONY: sanitise
SAN := -ffp-contract=off -fno-math-errno -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all
sanitise: $(HEADERS) src/provider.cpp tests/clock-contract.cpp
	@mkdir -p "$(OUT)"
	$(CXX) $(CPP) $(SAN) -fPIC -fvisibility=hidden -fno-rtti -fno-exceptions -shared \
	    src/provider.cpp -Wl,--version-script=exports.map -o "$(OUT)/instrumented.so"
	$(CXX) $(CPP) $(SAN) -no-pie tests/clock-contract.cpp -ldl -pthread -o "$(OUT)/sanitised"
	"$(OUT)/sanitised" "$(abspath $(OUT))/instrumented.so"

# For a clean implementation, accept a candidate independently of the source manifests.
.PHONY: conformance
conformance: $(OUT)/clock-contract
	@test -n "$(TEST_MODULE)" && test -f "$(TEST_MODULE)"
	"$<" "$(TEST_MODULE)" --model
