# Early Edo Japanese Temporal Clock · completeness register

| ID | Capability | Rule | Verification | Evidence |
| --- | --- | --- | --- | --- |
| 01 | Display and time grid | [Construction](README.md#construction-and-inverse-conversion) | [reference.hpp](../../tests/reference.hpp) | Compared with independent rules |
| 02 | Precision and wake time | [Worked example](README.md#worked-example) | [clock-contract.cpp](../../tests/clock-contract.cpp) | Transition cases |
| 03 | Presentation | [Reference](README.md) | checked_text and exact face checks | Sampled, translation coverage is partial |
| 04 | Failure and storage | [Buffer rules](README.md#buffer-and-failure-contract) | loader.hpp and the public callbacks | Bounds, terminator, rejected writes |
| 05 | Interface and isolation | [C interface](README.md#provider-interface) | tools/verify.sh and loader.hpp | Metadata, exports and dynamic dependencies |
| 06 | Concurrent calls | [Rebuild](REBUILD.md) | concurrent, extended mode | Eight workers and 80000 calls |
| 07 | Cost and compiler feedback | [Method](REBUILD.md#qualification-of-the-maintained-module) | benchmark.cpp and train.cpp | Measurement only |
| 08 | Historical applicability | [Scope](README.md#scope-and-uncertainty) | Published cases and variant review | Bounded by the cited evidence |
| 09 | Independent replacement | [Exercise](REBUILD.md#independent-implementation-exercise) | make conformance | Procedure supplied, separate rebuild required |
| 10 | Astronomical coefficients | [Numerical construction](README.md#numerical-construction-without-a-maths-library) | reference.hpp | Model comparison, physical accuracy limited |

## Measured domain

A test-only calculation in [reference.hpp](../../tests/reference.hpp) produces the expected face. The input sequence runs through 146097 UTC dates beginning on 1 January 2000 at two requested precisions. Locations, offsets and phases vary. This covers one Gregorian repeat of the civil input calendar. Solar geometry, rotation and geography have separate uncertainty. The samples do not cover every instant in each day.

Separate timer cases exercise both layouts, dates before the epoch, microsecond offsets on each side of boundaries, extreme civil offsets and the 2038 signed-second boundary. For every returned wait the suite compares readings on an interior grid, on the preceding millisecond and at the proposed wake. A valid retry can leave an unavailable reading unchanged. The extended run also compares 80000 readings across eight threads.

## What a passing result establishes

The two reconstructions differ seasonally because fixed added time and fixed solar altitude are different criteria. When no usable crossing exists print N/A 和時. Coordinate and time precision do not establish how an individual historical bell was struck.

The register separates model conformance, translation checks, implementation safety and historical scope. Presentation coverage samples the languages and operations indicated by the executable cases. Numeric computation outside the measured sequence, alternative historical conventions, and future rulings require separate evidence. Report changes in scope alongside the corresponding rule, examples and tests.
