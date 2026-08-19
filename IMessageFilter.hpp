#ifndef IMESSAGEFILTER_HPP
#define IMESSAGEFILTER_HPP

#include "Message.hpp"

class IMessageFilter {
public:
    virtual ~IMessageFilter() = default;
    virtual bool allow(const Message& msg) const = 0;
    virtual std::string name() const = 0;
};

#endif 