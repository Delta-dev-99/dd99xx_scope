# Changelog of dd99xx_scope

One section per release, newest first. Versions follow Semantic Versioning: before 1.0, a minor version may
break the API and the ABI. Each release is also a tag `vX.Y.Z` of this repository.

## 0.1.1

- the mirrors' CI runs once per release, not twice
- NOTICE files name the right years and drop the self-attribution line
- SPDX tags in every C++ file of the published components
- CONTRIBUTING, SECURITY, CODE_OF_CONDUCT and CHANGELOG in every public repository
- each public README shows its repository's CI status badge

## 0.1.0

First release of DD99XX's scope guards on their own: scope_exit, after the
Library Fundamentals TS v3, the same definition with and without
exceptions; a CMake package and a Bazel module.
