# Verification

Run `make check` for the original fixtures, metadata, direct and Common calls, boundary regressions and 80,000 calls from eight threads. Run `make audit-authorities` for an additional 400-year Gregorian cycle. It samples two precision settings for each of 146,097 days and adds 160 edge cases. The separate reference checks the face. The timer test observes the output one millisecond before the proposed change and at the proposed deadline. When there is no solar event, the retry interval may expire without a visible change.

Run `make sanitise` to build a separate AddressSanitizer and UndefinedBehaviorSanitizer test module. The instrumented module is excluded from packages.

Use `make release` with an empty dist directory and `make native-deb` to run the extended suite on the extracted packages. Pass the portable package first and the native package second to the isolated dpkg test.

```sh
version=$(cat VERSION)
bash tools/lifecycle.sh dist/*_"$version"_amd64.deb dist/*_"$version"+native1_amd64.deb
```

Both checksum lists in this directory are build inputs. Review any changes to the provider, tests or guide before running `bash tools/refresh-inputs.sh`.
