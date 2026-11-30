#pragma once

#include "rapidcheck/Maybe.h"

#if defined(__GNUC__)
#define RC_INTERNAL_DEPRECATED(msg) __attribute__((deprecated(msg)))
#elif defined(_MSC_VER)
#define RC_INTERNAL_DEPRECATED(msg) __declspec(deprecated(msg))
#else
#pragma message(                                                        \
    "You need to implement RC_INTERNAL_DEPRECATED for this compiler")
#endif

#if defined(RC_DONT_USE_RTTI)
#define RC_DETAIL_HAS_RTTI 0
#elif defined(__clang__)
#if __has_feature(cxx_rtti)
#define RC_DETAIL_HAS_RTTI 1
#else
#define RC_DETAIL_HAS_RTTI 0
#endif
#elif defined(__GNUG__)
#if defined(__GXX_RTTI)
#define RC_DETAIL_HAS_RTTI 1
#else
#define RC_DETAIL_HAS_RTTI 0
#endif
#elif defined(_MSC_VER)
#if defined(_CPPRTTI)
#define RC_DETAIL_HAS_RTTI 1
#else
#define RC_DETAIL_HAS_RTTI 0
#endif
#else
#define RC_DETAIL_HAS_RTTI 1
#endif

namespace rc {
namespace detail {

/// Demangles a mangled C++ name.
std::string demangle(const char *name);

/// Returns the value of the environment variable with the given name or
/// `Nothing` if it is not set.
Maybe<std::string> getEnvValue(const std::string &name);

} // namespace detail
} // namespace rc
