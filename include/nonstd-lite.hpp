// nonstd-lite-bundle — C++ standard library polyfills for embedded platforms.
//
// Include this header to get all polyfills, or include individual headers:
//   #include <nonstd/optional.hpp>
//   #include <nonstd/string_view.hpp>
//   #include <nonstd/variant.hpp>
//   #include <nonstd/span.hpp>
//   #include <nonstd/expected.hpp>
//   #include <nonstd/any.hpp>
//   #include <nonstd/byte.hpp>
//
// Each header auto-detects whether the real std:: implementation is available.
// When it is, nonstd::optional (etc.) aliases to std::optional. When it isn't,
// a standalone C++11 polyfill implementation is used.
//
// Bundled from https://github.com/martinmoene/nonstd-lite (BSL-1.0 license).
// See individual headers for version information.

#ifndef NONSTD_LITE_HPP
#define NONSTD_LITE_HPP

#include "nonstd/optional.hpp"
#include "nonstd/string_view.hpp"
#include "nonstd/variant.hpp"
#include "nonstd/span.hpp"
#include "nonstd/expected.hpp"
#include "nonstd/any.hpp"
#include "nonstd/byte.hpp"

#endif // NONSTD_LITE_HPP
