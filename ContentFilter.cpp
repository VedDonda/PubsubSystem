#include "ContentFilter.hpp"
#include <algorithm>
#include <cctype>
#include <sstream>

ContentFilter::ContentFilter(std::string keyword) {
    if (!keyword.empty()) {
        bannedKeywords_.push_back(std::move(keyword));
    }
}

void ContentFilter::addKeyword(std::string keyword) {
    if (keyword.empty()) return;
    std::lock_guard<std::mutex> lock(mutex_);
    bannedKeywords_.push_back(std::move(keyword));
}

void ContentFilter::clearKeywords() {
    std::lock_guard<std::mutex> lock(mutex_);
    bannedKeywords_.clear();
}

size_t ContentFilter::keywordCount() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return bannedKeywords_.size();
}

bool ContentFilter::allow(const Message& msg) const {
    std::lock_guard<std::mutex> lock(mutex_);
    const std::string& content = msg.getContent();

    for (const auto& keyword : bannedKeywords_) {
        auto it = std::search(
            content.begin(), content.end(),
            keyword.begin(),  keyword.end(),
            [](char a, char b) {
                return std::tolower((unsigned char)a) == std::tolower((unsigned char)b);
            });
        if (it != content.end())
            return false;
    }
    return true;
}

std::string ContentFilter::name() const {
    std::lock_guard<std::mutex> lock(mutex_);
    if (bannedKeywords_.empty()) return "ContentFilter(no keywords)";

    std::string result = "ContentFilter([";
    for (size_t i = 0; i < bannedKeywords_.size(); ++i) {
        if (i > 0) result += ", ";
        result += "\"" + bannedKeywords_[i] + "\"";
    }
    result += "])";
    return result;
}
