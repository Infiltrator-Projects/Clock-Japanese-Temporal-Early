# Early Edo Japanese Temporal Clock · validation

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

A test-only calculation in [reference.hpp](../tests/reference.hpp) produces the expected face. The input sequence runs through 146097 UTC dates beginning on 1 January 2000 at two requested precisions. Locations, offsets and phases vary. This covers one Gregorian repeat of the civil input calendar. Solar geometry, rotation and geography have separate uncertainty. The samples do not cover every instant in each day.

Separate timer cases exercise both layouts, dates before the epoch, microsecond offsets on each side of boundaries, extreme civil offsets and the 2038 signed-second boundary. For every returned wait the suite compares readings on an interior grid, on the preceding millisecond and at the proposed wake. A valid retry can leave an unavailable reading unchanged. The extended run also compares 80000 readings across eight threads.
