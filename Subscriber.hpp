#ifndef SUBSCRIBER_HPP
#define SUBSCRIBER_HPP

#include <string>
#include <vector>
#include <mutex>
#include "ISubscriber.hpp"

class Subscriber : public ISubscriber{
public:
    Subscriber(std::string id, std::string name);

    void onMessage(const Message& message) override;
    std::string getId() const override;
    std::string getName() const override;

    bool isActive() const;
    void setActive(bool status);

    void displayMessages();
    void clearMessages();
    size_t messageCount() const;

    void displayInfo() const;

private:
    std::string id_;
    std::string name_;
    bool active_;

    mutable std::mutex messageMutex_;
    std::vector<Message> messageQueue_;
};

#endif
