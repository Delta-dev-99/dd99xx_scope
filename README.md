# dd99xx::scope — scope guards

[![CI](https://github.com/Delta-dev-99/dd99xx_scope/actions/workflows/ci.yml/badge.svg)](https://github.com/Delta-dev-99/dd99xx_scope/actions/workflows/ci.yml)

`scope_exit` calls a function when the scope it guards ends, unless it was released first: the cleanup that a
`try`/`catch` would otherwise do, written once, and run whether the scope ends normally or by an exception. It follows
the Library Fundamentals TS v3 ([scopeguard.exit]); it is not part of the C++ standard.

```cpp
auto guard = scope_exit{[&] { undo_partial_work(); }};
do_work_that_may_fail();
guard.release(); // success: nothing to undo
```

- `scope_exit{f}`: copies or moves `f` (any callable with no arguments). If that copy throws, `f` is called and the
  exception propagates.
- `release()`: the function will not be called.
- Move-only: moving a guard transfers the duty to call the function, and releases the source.
- No exceptions of its own, and no `try` block or `#ifdef __cpp_exceptions`: the same definition works in builds with
  and without exceptions.

The TS's `scope_fail` and `scope_success` (and `unique_resource`) are not provided yet.

## Using it

The header is `<dd99xx/scope/scope_exit.hpp>`. It needs a C++23 compiler and standard library, nothing else.

Names are in namespace `dd99xx` (versioned as `dd99xx_scope_v1`). It has no dependencies beyond the standard library.

### With CMake

From the repository, at a release tag (an installed package is used instead if `find_package` finds one):

```cmake
include(FetchContent)
FetchContent_Declare(
    dd99xx_scope
    GIT_REPOSITORY https://github.com/Delta-dev-99/dd99xx_scope.git
    GIT_TAG v0.1.1
    FIND_PACKAGE_ARGS 0.1.1 CONFIG
)
FetchContent_MakeAvailable(dd99xx_scope)

target_link_libraries(my_target PRIVATE dd99xx::scope)
```

Or install it (`cmake -B build && cmake --install build --prefix <prefix>`) and use
`find_package(dd99xx_scope 0.1.1 CONFIG REQUIRED)`. CMake 3.24 or newer.

### With Bazel

```starlark
bazel_dep(name = "dd99xx_scope", version = "0.1.1")

# until the module is in a registry
git_override(
    module_name = "dd99xx_scope",
    remote = "https://github.com/Delta-dev-99/dd99xx_scope.git",
    tag = "v0.1.1",
)
```

and depend on `@dd99xx_scope//:scope`. Bazel 9; build with `--cxxopt=-std=c++23`.

### Releases

Versions follow SemVer. Before 1.0, the API and ABI may change between minor versions; the names stay in the
`dd99xx_scope_v1` namespace until 1.0, which will move them to `dd99xx_scope_v1_1`, so that code built against a 0.x
release does not link with 1.0.

This repository is generated from DD99XX, where the component is developed: issues are welcome here, and pull
requests are ported there.

## License

Licensed under the Apache License, Version 2.0 (`LICENSE`, `NOTICE`).
