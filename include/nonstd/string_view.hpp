// Public entry for nonstd::string_view — works on every supported platform.
//
// Disables string_view-lite's optional std::ostream insertion by default,
// because <ostream> isn't available on every embedded toolchain (notably
// AVR). Define NONSTD_LITE_STRING_VIEW_WITH_OSTREAM before including this
// header to opt back in on platforms that have <ostream>.
#ifndef NONSTD_LITE_BUNDLE_STRING_VIEW_HPP
#define NONSTD_LITE_BUNDLE_STRING_VIEW_HPP

#if !defined(NONSTD_LITE_STRING_VIEW_WITH_OSTREAM) && !defined(nssv_CONFIG_NO_STREAM_INSERTION)
#  define nssv_CONFIG_NO_STREAM_INSERTION 1
#endif

// Disable std::string conversion methods and std::hash specializations
// unless the user opts in. These require a fully-functional <string>/
// std::basic_string, which AVR's avr-libstdcpp doesn't ship. Define
// NONSTD_LITE_STRING_VIEW_WITH_STD_STRING to opt back in on platforms
// that have it.
#if !defined(NONSTD_LITE_STRING_VIEW_WITH_STD_STRING)
#  if !defined(nssv_CONFIG_CONVERSION_STD_STRING_CLASS_METHODS)
#    define nssv_CONFIG_CONVERSION_STD_STRING_CLASS_METHODS 0
#  endif
#  if !defined(nssv_CONFIG_CONVERSION_STD_STRING_FREE_FUNCTIONS)
#    define nssv_CONFIG_CONVERSION_STD_STRING_FREE_FUNCTIONS 0
#  endif
#  if !defined(nssv_HAVE_STD_HASH)
#    define nssv_HAVE_STD_HASH 0
#  endif
#endif

#include <exception>  // ensures std::terminate is available
#include "../nonstd-lite-impl/string_view.hpp"

#endif
