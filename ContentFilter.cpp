#include "ContentFilter.hpp"
#include <algorithm>
#include <cctype>

ContentFilter::ContentFilter(std::string bannedKeyword)
    : bannedKeyword_(std::move(bannedKeyword)) {}

bool ContentFilter::allow(const Message& msg) const {
    const std::string& content = msg.getContent();
    auto it = std::search(
        content.begin(), content.end(),
        bannedKeyword_.begin(), bannedKeyword_.end(),
        [](char a, char b) {
            return std::tolower((unsigned char)a) == std::tolower((unsigned char)b);
        });
    return it == content.end();
}

std::string ContentFilter::name() const {
    return "ContentFilter(\"" + bannedKeyword_ + "\")";
}
