# Early Edo Japanese Temporal Clock

Japanese wadokei kept unequal hours, futeijihō. Day and night each contain six intervals. The number of bell strokes falls from six to four then from nine to seven in each half. A branch name distinguishes the two occurrences of a bell count. The day begins at ake-mutsu and the night at kure-mutsu.

The InfiltratorOS clock resource `japanese-temporal-early` implements the [Early Edo Japanese Temporal Clock reference](docs/reference/README.md). The reference covers the selected historical convention, calculations, numerical limits, worked examples, vocabulary, public interface and sources.

- [Offline reconstruction and independent testing](docs/reference/REBUILD.md)
- [Feature and evidence register](docs/reference/COVERAGE.md)
- [Illustrated reading guide](docs/GUIDE.pdf)
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Early Edo Japanese Temporal Clock.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

The two reconstructions differ seasonally because fixed added time and fixed solar altitude are different criteria. When no usable crossing exists print N/A 和時. Coordinate and time precision do not establish how an individual historical bell was struck.
