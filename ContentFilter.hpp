#ifndef CONTENTFILTER_HPP
#define CONTENTFILTER_HPP

#include "IMessageFilter.hpp"
#include <string>

class ContentFilter : public IMessageFilter {
public:
    explicit ContentFilter(std::string bannedKeyword);

    bool allow(const Message& msg) const override;
    std::string name() const override;

private:
    std::string bannedKeyword_;
};

#endif
