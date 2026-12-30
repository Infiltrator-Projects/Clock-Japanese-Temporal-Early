> Historical record from an earlier revision. Its test paths, dependencies and results belong to that revision. See the [current reference and test scope](reference/COVERAGE.md).

# Review of 1.0.14

A rejected output leaves the buffer and length untouched. The timer wakes on the first valid millisecond after polar unavailability. The early Edo model keeps its fixed 36-minute extensions.

The [baseline](https://github.com/Infiltrator-Projects/Clock-Japanese-Temporal-Early/tree/f46cb7c0823e222b5fba42cb677cd54f8ca19971) module has SHA-256 `e3bbe959a06340367ac9d05715d811dbfe22b5e7d401a75bde8ff44b42b646d1`. Its portable Debian archive has SHA-256 `979df4cf9dcd442122fcb6a3087e0974873e84f5d60b8342f847df15ddb329bd`.

The [regression suite](../tests/clock-contract.cpp) exercises the provider and the public loader. The reference implementation is separate from the production headers. These tests establish agreement with the stated clock model. They do not measure the accuracy of real-world observations.
