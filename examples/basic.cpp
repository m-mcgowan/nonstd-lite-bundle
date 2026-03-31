// Basic example: use polyfilled optional and string_view
#include <nonstd/optional.hpp>
#include <nonstd/string_view.hpp>

nonstd::optional<int> parse_int(nonstd::string_view s) {
    if (s.empty()) return nonstd::nullopt;
    int result = 0;
    for (auto c : s) {
        if (c < '0' || c > '9') return nonstd::nullopt;
        result = result * 10 + (c - '0');
    }
    return result;
}

auto main() -> int {
    auto val = parse_int("42");
    return val.has_value() && val.value() == 42 ? 0 : 1;
}
