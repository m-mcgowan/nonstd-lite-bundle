// Public entry for nonstd::span — works on every supported platform.
//
// This wrapper sets up prerequisites that the bundled span-lite implementation
// expects (notably std::terminate, which not every embedded toolchain ships)
// and then includes the upstream span-lite content.
//
// Use this header to get nonstd::span at C++11+. At C++20 with a real
// std::span available, nonstd::span is an alias for it (zero overhead).
#ifndef NONSTD_LITE_BUNDLE_SPAN_HPP
#define NONSTD_LITE_BUNDLE_SPAN_HPP

#include <exception>  // ensures std::terminate is available
#include "../nonstd-lite-impl/span.hpp"

#endif
