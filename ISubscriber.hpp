#ifndef ISUBSCRIBER_HPP
#define ISUBSCRIBER_HPP

#include <string>
#include "Message.hpp"

class ISubscriber {
public:
    virtual ~ISubscriber() = default;
    virtual void onMessage(const Message& message) = 0;

    virtual std::string getId() const = 0;
    virtual std::string getName() const = 0;
};

#endif 
