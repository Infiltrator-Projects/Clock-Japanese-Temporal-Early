# Packaging and installation

The package `infiltrator-clock-japanese-temporal-early` owns two files.

- `/System/Resources/Clocks/Early Edo Japanese Temporal Clock.so`
- `/System/Resources/Documentation/Clock-Japanese-Temporal-Early.pdf`

Its `Replaces` field supports transfer from `infiltrator-calendar-resources`. Neither build has maintainer scripts or runtime package requirements. The existing Common static archive is a build input. The installed clock does not access it.

| Target | Purpose |
| --- | --- |
| `make deb` | Portable amd64 with generic tuning, -O2 and LTO |
| `make native-deb` | Host-specific code with -O3, LTO and two-pass profile feedback |
| `make release` | Portable package and a text installer in an initially empty dist directory |

## Native installer

The installer retrieves and checks the exact source commit, the Common submodule URL and revision, and the version. The default `aggressive` profile instruments a disposable training executable. It performs 8,192 real callback calls before the provider is recompiled using measured execution counts. A missing profile fails the build. The `native` profile uses local CPU tuning without training. Both use the `+native1` version suffix. The `portable` profile creates a generic amd64 package.

With the development tools installed, the following command builds and validates a local package without installing anything.

```sh
bash clock-japanese-temporal-early-1.0.15-native-installer.run --build-only --output ./packages
```

Normal installation runs from an ordinary account. It can use apt and sudo to provide missing build tools and install the resulting package. The operating system worker can supply `--system-package-mode`. Use `--jobs N` to choose build parallelism. The installer needs network access. The installed module works offline.

## Release checks

The workflow checks out the pinned revision and runs the generated installer against it. It checks the portable and native Debian payloads and installs them under a temporary dpkg root. It verifies ownership, file digests, upgrades and removal including transfer from the legacy package. Only a successful run on main can publish a release. The preview artifact includes the portable archive, the native installer and the machine-readable contract.
