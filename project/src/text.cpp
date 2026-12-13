#include "text.h"

#include <algorithm>
#include <cctype>
#include <string>

namespace nano_edr {

namespace {

bool CharEqualsIgnoreCase(char a, char b) {
    return std::tolower(static_cast<unsigned char>(a)) ==
           std::tolower(static_cast<unsigned char>(b));
}

}  // namespace

bool EqualsIgnoreCase(const std::string& a, const std::string& b) {
    return std::ranges::equal(a, b, CharEqualsIgnoreCase);
}

bool ContainsIgnoreCase(const std::string& text, const std::string& needle) {
    if (needle.empty()) {
        return true;
    }
    if (needle.size() > text.size()) {
        return false;
    }
    auto it = std::ranges::search(text, needle, CharEqualsIgnoreCase);
    return !it.empty();
}

bool EndsWithIgnoreCase(const std::string& text, const std::string& suffix) {
    if (suffix.size() > text.size()) {
        return false;
    }
    return std::equal(suffix.rbegin(), suffix.rend(), text.rbegin(),
                      CharEqualsIgnoreCase);
}

}  // namespace nano_edr
