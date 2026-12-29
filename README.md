# Early Edo Japanese Temporal Clock

The early Edo seasonal clock divides the interval between dawn and dusk into six toki and the complementary night into six more. It uses the pre-Kansei fixed offset convention.

If the model's sunrise and sunset are 06:00 and 18:00 apparent solar time, dawn and dusk are 05:24 and 18:36. Each daylight toki is 132 minutes, so the transition from U to Tatsu is 07:36. Each night toki is 108 minutes.

## Version 1.0.15

A rejected output leaves the buffer and length untouched. The timer wakes on the first valid millisecond after polar unavailability. The early Edo model keeps its fixed 36-minute extensions.

This freestanding C++20 module implements the existing version 1 clock interface. It has no dynamic imports, startup constructors or runtime library dependencies. The pinned Common checkout supplies the public interface, test loader and packaging helpers. Neither build requires ICU.

## Build and test

Use a Linux checkout with Git, GNU Make, GCC and G++ with C++20 support, binutils, Bash and dpkg.

```sh
git submodule update --init --recursive
make -j4 check
make -j4 audit-authorities
make -j4 sanitise
```

Use `make deb` for portable amd64 and `make native-deb` for a trained native package. The release workflow tests rewrite branches. Publication runs only on main.

[Illustrated guide](docs/GUIDE.pdf) · [Clock model](docs/MODEL.md) · [Benchmarks](docs/COMPARISON.md) · [Verification](docs/VALIDATION.md) · [Packaging](docs/PACKAGING.md) · [Source history](SOURCE.md)
