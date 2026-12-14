// SPDX-FileCopyrightText: 2026 dd99
// SPDX-License-Identifier: Apache-2.0

// scope_exit ([scopeguard.exit], Library Fundamentals TS v3).
// Regression tests for:
//  - construction from an rvalue lambda was ambiguous
//  - moving a released guard produced an active one
// If copying the exit function throws, it is called and the exception propagates; done without a `try` block or
// `#ifdef __cpp_exceptions` in the library, checked here with exceptions enabled.
#include <dd99xx/scope/scope_exit.hpp>
#include <dd99xx_test/check.hpp>

namespace S = dd99xx_scope_extensions_namespace;

static int calls = 0;
static void increment() { ++calls; }

struct counter
{
    int * target;
    void operator()() const noexcept { ++*target; }
};

// an exit function whose copy throws when asked to; counts the calls of every copy (and of the original)
struct copy_may_throw
{
    int * target;
    bool throw_on_copy;
    copy_may_throw(int * t, bool throws) : target(t), throw_on_copy(throws) {}
    copy_may_throw(const copy_may_throw & other) : target(other.target), throw_on_copy(other.throw_on_copy)
    {
#ifdef __cpp_exceptions
        if (throw_on_copy) throw 42;
#endif
    }
    void operator()() const noexcept { ++*target; }
};

int main()
{
    // an lvalue exit function is copied; when the copy succeeds, it is called once, at scope exit
    {
        int n = 0;
        {
            copy_may_throw f{&n, false};
            S::scope_exit guard{f};
            DD99XX_CHECK(n == 0);
        }
        DD99XX_CHECK(n == 1);
    }
#ifdef __cpp_exceptions
    // when the copy throws: the original is called once and the exception reaches the caller
    {
        int n = 0;
        bool caught = false;
        try
        {
            copy_may_throw f{&n, true};
            S::scope_exit guard{f};
        }
        catch (int value) { caught = value == 42; }
        DD99XX_CHECK(caught && n == 1);
    }
#endif

    // runs on scope exit; constructed from an rvalue (the common case)
    calls = 0;
    {
        auto guard = S::scope_exit{[] { ++calls; }};
        DD99XX_CHECK(calls == 0);
    }
    DD99XX_CHECK(calls == 1);

    // constructed from an lvalue
    calls = 0;
    {
        auto f = &increment;
        S::scope_exit guard{f};
    }
    DD99XX_CHECK(calls == 1);

    // release() disables it
    calls = 0;
    {
        S::scope_exit guard{&increment};
        guard.release();
    }
    DD99XX_CHECK(calls == 0);

    // moving transfers responsibility: runs exactly once
    int n = 0;
    {
        S::scope_exit a{counter{&n}};
        S::scope_exit b{static_cast<S::scope_exit<counter> &&>(a)};
    }
    DD99XX_CHECK(n == 1);

    // moving a released guard keeps it released
    n = 0;
    {
        S::scope_exit a{counter{&n}};
        a.release();
        S::scope_exit b{static_cast<S::scope_exit<counter> &&>(a)};
    }
    DD99XX_CHECK(n == 0);

    // not copyable
    static_assert(!__is_constructible(S::scope_exit<counter>, const S::scope_exit<counter> &));
    static_assert(!__is_assignable(S::scope_exit<counter> &, S::scope_exit<counter> &&));

    return DD99XX_TEST_RESULT();
}
