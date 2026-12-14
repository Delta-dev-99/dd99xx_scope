// SPDX-FileCopyrightText: 2026 dd99
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <concepts>
#include <type_traits>
#include <utility>

// ********************
// *** NON STANDARD ***
// ********************
// `scope_exit` is specified by the Library Fundamentals TS v3 ([scopeguard.exit]), not by the C++ standard.

#ifdef dd99xx_scope_namespace // scope library included in build
    #define dd99xx_scope_extensions_namespace dd99xx_scope_namespace
#else
    #define dd99xx_scope_extensions_namespace dd99xx
#endif



namespace dd99xx_scope_extensions_namespace
{
    inline namespace dd99xx_scope_v1
    {

        template <class Fn>
        struct [[nodiscard]] scope_exit
        {
        private:
            // Initialize from `std::forward<Fn_Arg>(f)` only if that cannot throw; otherwise copy from `f`,
            // so that `f` is still intact to be called if the copy throws.
            template <class Fn_Arg>
            static constexpr bool forwards = !std::is_lvalue_reference_v<Fn_Arg> && std::is_nothrow_constructible_v<Fn, Fn_Arg>;

            template <class Fn_Arg>
            static constexpr std::conditional_t<forwards<Fn_Arg>, Fn_Arg &&, Fn_Arg &>
            select(Fn_Arg & f) noexcept
            { return static_cast<std::conditional_t<forwards<Fn_Arg>, Fn_Arg &&, Fn_Arg &>>(f); }

            // [scopeguard.exit]: if initializing the exit function throws, `f()` is called. Done by a destructor, not
            // by a `try` block: the guard is a temporary of the delegating constructor's call, destroyed after the
            // target constructor has finished; if that throws, it is destroyed while the exception propagates and
            // calls `f`, otherwise the target constructor has dismissed it. One definition for every build (no
            // `#ifdef __cpp_exceptions`, which would differ between translation units built with and without
            // exceptions); without exceptions it is always dismissed, and optimized away.
            template <class Fn_Arg>
            struct call_on_failure
            {
                std::remove_reference_t<Fn_Arg> & f;
                bool dismissed = false;

                ~call_on_failure()
                {
                    if (!dismissed)
                        f();
                }
            };

            struct guarded_tag { explicit guarded_tag() = default; };

            template <class Fn_Arg>
            scope_exit(guarded_tag, call_on_failure<Fn_Arg> && guard)
            noexcept(std::is_nothrow_constructible_v<Fn, Fn_Arg> || std::is_nothrow_constructible_v<Fn, Fn_Arg &>)
                : m_exit_function(select<Fn_Arg>(guard.f))
            { guard.dismissed = true; }

        public:
            template <class Fn_Arg>
            requires (!std::same_as<std::remove_cvref_t<Fn_Arg>, scope_exit> && std::constructible_from<Fn, Fn_Arg>)
            explicit
            scope_exit(Fn_Arg && f)
            noexcept(std::is_nothrow_constructible_v<Fn, Fn_Arg> || std::is_nothrow_constructible_v<Fn, Fn_Arg &>)
                : scope_exit(guarded_tag{}, call_on_failure<Fn_Arg>{f})
            { }

            scope_exit(scope_exit && rhs) noexcept
            requires (std::is_nothrow_move_constructible_v<Fn>)
                : m_exit_function(std::move(rhs.m_exit_function))
                , m_enabled(rhs.m_enabled)
            { rhs.release(); }

            scope_exit(scope_exit && rhs)
            noexcept(std::is_nothrow_copy_constructible_v<Fn>)
            requires (!std::is_nothrow_move_constructible_v<Fn> && std::is_copy_constructible_v<Fn>)
                : m_exit_function(rhs.m_exit_function)
                , m_enabled(rhs.m_enabled)
            { rhs.release(); }

            scope_exit(const scope_exit &) = delete;
            scope_exit & operator=(const scope_exit &) = delete;
            scope_exit & operator=(scope_exit &&) = delete;

            ~scope_exit() noexcept
            {
                if (m_enabled)
                    m_exit_function();
            }

            void release() noexcept { m_enabled = false; }

        private:
            [[no_unique_address]] Fn m_exit_function;
            bool m_enabled = true;
        };

        template <class Fn>
        scope_exit(Fn) -> scope_exit<Fn>;

    }
}
