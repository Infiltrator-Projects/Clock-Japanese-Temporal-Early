> These timings describe a prior release. For the current workload see the [benchmark procedure](reference/REBUILD.md).

# Early Edo Japanese Temporal Clock on Linux x86-64

The released C 1.0.14 module occupied 26,760 bytes. The stripped C++20 1.0.15 portable module occupies 21,696 bytes, a reduction of 18.9%. The trained native module occupies 21,696 bytes on this host. Both builds have zero dynamic imports and zero required libraries.

## Portable benchmark

| Operation | Original ns | C++20 ns | Old / new |
| --- | ---: | ---: | ---: |
| Format, default | 10909.93 | 415.59 | 26.25× |
| Format, fine request | 9162.07 | 354.13 | 25.87× |
| Next tick, default | 193751.13 | 65242.75 | 2.97× |
| Next tick, fine request | 152667.02 | 46811.44 | 3.26× |

Each value is the median thread CPU time per call over 15 alternating batches of 1,600 calls. Both modules used the same Common loader, instants and coordinates. Formatting used Australian English and alternated horizontal and vertical layouts. The fine request sets the host precision flag. A clock with fixed units can return the same result for both requests. Ratios greater than one favour the rewrite. Batch times varied on this shared build host. Small differences can be noise. [The raw data](../VALIDATION-RESULTS.json) includes the measured ranges.

## Reproduction

Extract the original module from the [1.0.14 release](https://github.com/Infiltrator-Projects/Clock-Japanese-Temporal-Early/releases/tag/v1.0.14) and check its digest against the [review](FORENSIC-AUDIT.md). Run `make -s benchmark BASELINE="/absolute/path/to/Early Edo Japanese Temporal Clock.so"` in this checkout. The [correctness tests](VALIDATION.md) run separately from the benchmark.
