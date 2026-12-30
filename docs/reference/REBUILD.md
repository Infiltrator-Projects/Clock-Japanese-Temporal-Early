# Reconstructing Early Edo Japanese Temporal Clock

## Independent implementation exercise

Start in an empty working directory. Copy the reference directory, the public interface directory, exports.map and the test suite. Keep any i18n directory with the reference data. No network lookup is required to recover the selected rules. Keep the former module, generated objects, old test output and implementation files outside the exercise. Use a C++20 compiler, standard system headers, GNU Make and Linux binutils. The GNU/Linux native dynamic loader and standard C++ runtime belong to the host test program. The shared resource is freestanding.

1. Derive the worked example by hand. Record the epoch, units, selection of historical variant and rounding choices. Resolve any difference before coding.
2. Implement [the construction](README.md#construction-and-inverse-conversion) with checked arithmetic. Keep internal values numeric. Compute a new reading from each trial instant for scheduling. Do not round a phase before selecting its visible unit.
3. Build the renderer using the vocabulary in this edition. If local catalogues are present, map each names.txt entry through the selected PO translation, falling back to the original text. Preserve required prefixes, punctuation and Unicode exactly. Precompute lengths in bytes, reserve the terminator and write once.
4. Implement [the provider interface](README.md#provider-interface) using only the included declaration headers. Keep the C entry points visible and all other symbols private. Use no runtime constructors. Provide a private trapping failure routine if the compiler emits a stack-protector helper. Implement any required arithmetic locally.
5. Compile the independent candidate. The command below assumes one translation unit named candidate.cpp with public functions marked for default visibility. Split it into more files if useful.

```sh
g++ -std=c++20 -O2 -Iinterface -fPIC -fvisibility=hidden -ffreestanding \
    -fno-exceptions -fno-rtti -fno-builtin -ffp-contract=off \
    -fno-tree-loop-distribute-patterns -shared -nostdlib \
    -Wl,-z,defs,-z,now,-z,relro,--version-script=exports.map \
    candidate.cpp -o candidate.so
readelf -dW candidate.so
nm -D candidate.so
```

The dynamic table must contain no NEEDED, INIT or FINI tags. Undefined imports are forbidden. Confirm the ID and both exported tables before relying on the result.

## Independent test invocation

Run the following from the reference checkout. It needs the Makefile, interface, tools/headers.sha256, tests and the local reference data. The candidate may reside elsewhere. This route leaves the source manifests intact and bypasses no candidate assertions.

```sh
make conformance TEST_MODULE=/absolute/path/candidate.so
```

Alternatively, to work with the original implementation directory completely absent, run the native test driver directly at the repository root.

```sh
g++ -std=c++20 -O2 -Iinterface tests/clock-contract.cpp -pthread -ldl -o examiner
./examiner /absolute/path/candidate.so --model
```

The driver uses only the public table. The [independent rule calculation](../../tests/reference.hpp) belongs to the examiner. Never compile that file into the candidate. Keep the expected rules fixed while evaluating a new candidate. If a test disagrees, retain the smallest input, the expected fields or text, the actual result and the supporting rule. Amend the reference only after checking the primary evidence.

## Qualification of the maintained module

```sh
make check
make audit-authorities
make sanitise
make benchmark BASELINE="/absolute/path/previous.so"
```

The default build requires no network, Common checkout, ICU, GLib, external testing framework or package download. The legacy Common pin remains for release identity and upstream workflow bookkeeping. `interface/infiltratr` contains the ABI headers. Verify them with `sha256sum -c tools/headers.sha256`. Standalone builds and tests never compile the Common library. Debian packaging uses dpkg tools. The network installer deliberately retrieves its pinned source release.

The benchmark warms both modules before timing. Seven paired passes alternate order over 4096 inputs each. Each number is the median thread CPU time per sample. Run a baseline on the same machine before drawing performance conclusions. The native profile uses a separate workload for compiler feedback. Timing and training do not determine expected answers.

## Maintaining evidence

Keep dated rows with their source, version and day convention. Retain observations separately from projections. For a new publication, check overlaps, investigate discrepancies, update the stated range, then derive fresh test cases and re-run both end boundaries. For astronomy preserve time scale, units, longitude sign and table version. For a change of convention give the alternative a distinct identity if existing labels would become ambiguous.

After reviewing source, guide, test or reference changes, run `bash tools/refresh-inputs.sh` and inspect both checksum manifests. A passing suite is evidence for the listed cases. Exhaustive verification of a complete replacement requires implementing it independently and testing it, even when the documentary inputs are all present.
