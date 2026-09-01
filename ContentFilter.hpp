#ifndef CONTENTFILTER_HPP
#define CONTENTFILTER_HPP

#include "IMessageFilter.hpp"
#include <string>
#include <vector>
#include <mutex>

class ContentFilter : public IMessageFilter {
public:
    explicit ContentFilter(std::string keyword = "");

    void addKeyword(std::string keyword);

    void clearKeywords();
    size_t keywordCount() const;

    bool allow(const Message& msg) const override;
    std::string name() const override;

private:
    mutable std::mutex mutex_;
    std::vector<std::string> bannedKeywords_;
};

#endif
