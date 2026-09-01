#ifndef TOPIC_HPP
#define TOPIC_HPP

#include <string>
#include <vector>
#include <mutex>
#include <memory>
#include "ISubscriber.hpp"
#include "IMessageFilter.hpp"
#include "ThreadPool.hpp"

class Topic {
public:
    Topic(std::string name, std::string description);

    std::string getName() const;
    std::string getDescription() const;
    bool isActive() const;

    void addSubscriber(ISubscriber *subscriber);
    void removeSubscriber(const std::string &subscriberId);
    size_t subscriberCount() const;
    void publishMessage(const Message &message, ThreadPool &pool);

    void addFilter(std::unique_ptr<IMessageFilter> filter);
    void clearFilters();
    std::vector<IMessageFilter*> getFilters() const;

    void setActive(bool status);
    void displayInfo() const;

private:
    bool passesFilters(const Message &msg) const;

    std::string name_;
    std::string description_;
    bool active_;

    mutable std::mutex subscribersMutex_;
    std::vector<ISubscriber *> subscribers_;

    mutable std::mutex filtersMutex_;
    std::vector<std::unique_ptr<IMessageFilter>> filters_;
};

#endif