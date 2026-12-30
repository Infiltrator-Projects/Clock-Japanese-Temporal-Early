# Early Edo Japanese Temporal Clock · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

Japanese wadokei kept unequal hours, futeijihō. Day and night each contain six intervals. The number of bell strokes falls from six to four then from nine to seven in each half. A branch name distinguishes the two occurrences of a bell count. The day begins at ake-mutsu and the night at kure-mutsu.

For the early model compute half-day H in seconds at solar altitude −0.833°. Add 2160 seconds to H to extend both edges by 36 minutes. Require an original crossing and 0<H+2160<43200. Use instantaneous apparent phase, split day and night separately, and index each by floor(6q). Map the day to positions 0–5, the night to 6–11. Bell values indexed modulo six are 六 五 四 九 八 七.
