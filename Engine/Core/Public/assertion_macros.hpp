#pragma once

#include <cstdarg>
#include <cstdio>
#include <cstdlib>


#ifndef ENGINE_ENABLE_CHECKS
#ifndef NDEBUG
#define ENGINE_ENABLE_CHECKS 1
#else
#define ENGINE_ENABLE_CHECKS 0
#endif
#endif


#if defined(_MSC_VER)
#define ENGINE_DEBUG_BREAK() __debugbreak()
#elif defined(__clang__)
#define ENGINE_DEBUG_BREAK() __builtin_debugtrap()
#elif defined(__GNUC__)
#include <csignal>
#define ENGINE_DEBUG_BREAK() std::raise(SIGTRAP)
#else
#define ENGINE_DEBUG_BREAK() std::abort()
#endif

#if defined(__GNUC__) || defined(__clang__)
#define ENGINE_FUNC __PRETTY_FUNCTION__
#elif defined(_MSC_VER)
#define ENGINE_FUNC __FUNCSIG__
#else
#define ENGINE_FUNC __func__
#endif

#if ENGINE_ENABLE_CHECKS

namespace Engine::Assert
{
    inline void Report(const char* kind, const char* expr, const char* file,
        int line, const char* func, const char* fmt = nullptr, ...)
    {
        std::fprintf(stderr, "\n[%s] %s\n  File: %s:%d\n  Func: %s\n",
            kind, expr, file, line, func);
        if (fmt)
        {
            char buffer[1024];
            va_list args;
            va_start(args, fmt);
            std::vsnprintf(buffer, sizeof(buffer), fmt, args);
            va_end(args);
            std::fprintf(stderr, "  Msg:  %s\n", buffer);
        }
        std::fflush(stderr);
    }
}

// --- check: fatal. Breaks in debugger then aborts. -------------------------
#define check(expr)                                                              \
    do {                                                                         \
        if (!(expr)) {                                                           \
            ::Engine::Assert::Report("CHECK FAILED", #expr, __FILE__, __LINE__,  \
                                     ENGINE_FUNC);                               \
            ENGINE_DEBUG_BREAK();                                                \
            std::abort();                                                        \
        }                                                                        \
    } while (0)

#define checkf(expr, fmt, ...)                                                   \
    do {                                                                         \
        if (!(expr)) {                                                           \
            ::Engine::Assert::Report("CHECK FAILED", #expr, __FILE__, __LINE__,  \
                                     ENGINE_FUNC, fmt, ##__VA_ARGS__);           \
            ENGINE_DEBUG_BREAK();                                                \
            std::abort();                                                        \
        }                                                                        \
    } while (0)

// --- verify: like check, but expr is ALWAYS evaluated (even in release) ----
#define verify(expr)           check(expr)
#define verifyf(expr, fmt, ...) checkf(expr, fmt, ##__VA_ARGS__)

// --- ensure: non-fatal, reports once per call site, returns the bool -------
#define ensure(expr) ensureMsgf(expr, nullptr)

#define ensureMsgf(expr, fmt, ...)                                               \
    (!!(expr) || ([&]() -> bool {                                                \
        static bool reported = false;                                            \
        if (!reported) {                                                         \
            reported = true;                                                     \
            ::Engine::Assert::Report("ENSURE FAILED", #expr, __FILE__, __LINE__, \
                                     ENGINE_FUNC, fmt, ##__VA_ARGS__);           \
            ENGINE_DEBUG_BREAK();                                                \
        }                                                                        \
        return false;                                                            \
    }()))

// --- flow markers ----------------------------------------------------------
#define checkNoEntry()  checkf(false, "Enclosing block should never be called")
#define unimplemented() checkf(false, "Unimplemented function called")
#define checkNoReentry()                                                         \
    do {                                                                         \
        static bool entered = false;                                             \
        checkf(!entered, "Block was re-entered");                                \
        entered = true;                                                          \
    } while (0)

// --- checkSlow: for expensive checks, extra opt-in -------------------------
#ifdef ENGINE_ENABLE_SLOW_CHECKS
#define checkSlow(expr)          check(expr)
#define checkfSlow(expr, ...)    checkf(expr, __VA_ARGS__)
#else
#define checkSlow(expr)          ((void)0)
#define checkfSlow(expr, ...)    ((void)0)
#endif

#else // !ENGINE_ENABLE_CHECKS  -> everything compiled out

#define check(expr)               ((void)0)
#define checkf(expr, ...)         ((void)0)
#define verify(expr)              ((void)(expr))
#define verifyf(expr, ...)        ((void)(expr))
#define ensure(expr)              (!!(expr))
#define ensureMsgf(expr, ...)     (!!(expr))
#define checkNoEntry()            ((void)0)
#define checkNoReentry()          ((void)0)
#define unimplemented()           ((void)0)
#define checkSlow(expr)           ((void)0)
#define checkfSlow(expr, ...)     ((void)0)

#endif