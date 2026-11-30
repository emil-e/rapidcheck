# Security Policy

## Supported Versions

Security fixes are applied to the `master` branch. Downstream packagers and CMake `FetchContent` / Git submodule users should track the latest commit on `master`.

| Version / Branch | Supported |
| ---------------- | --------- |
| `master`         | Yes       |

## Reporting a Vulnerability

RapidCheck is a C++ testing library typically linked into non-production test binaries, though some components (such as reproduction/configuration string parsers in `src/detail/MapParser.cpp` and `src/detail/Serialization.cpp`) parse external environment variables (`RC_PARAMS`) or serialized reproduction strings.

If you discover a memory safety issue, undefined behavior, or supply-chain vulnerability:

1. **Prefer private disclosure**: Use [GitHub Private Vulnerability Reporting](https://github.com/emil-e/rapidcheck/security/advisories/new) if enabled on the repository.
2. **Include a minimal reproducer**: Provide the compiler version, CMake flags, sanitizer output (AddressSanitizer / UndefinedBehaviorSanitizer), and the minimal `RC_PARAMS` or C++ snippet needed to reproduce the issue.
3. Please avoid filing public issues for unpatched vulnerabilities that could affect CI pipelines consuming untrusted reproduction strings until maintainers have had reasonable time to respond.
