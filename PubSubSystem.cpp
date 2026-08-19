#include "PubSubSystem.hpp"
#include <iostream>

PubSubSystem::PubSubSystem(size_t threadCount)
    : pool_(threadCount) {}

Topic* PubSubSystem::createTopic(const std::string& name, const std::string& description) {
    std::lock_guard<std::mutex> lock(topicsMutex_);
    if (topics_.count(name)) return nullptr;

    auto topic = std::make_unique<Topic>(name, description);
    Topic* raw = topic.get();
    topics_.emplace(name, std::move(topic));
    return raw;
}

void PubSubSystem::removeTopic(const std::string& topicName) {
    std::lock_guard<std::mutex> lock(topicsMutex_);
    topics_.erase(topicName);
}

Topic* PubSubSystem::findTopic(const std::string& topicName) const {
    std::lock_guard<std::mutex> lock(topicsMutex_);
    auto it = topics_.find(topicName);
    return (it != topics_.end()) ? it->second.get() : nullptr;
}

bool PubSubSystem::addTopicFilter(const std::string& topicName, std::unique_ptr<IMessageFilter> filter) {
    Topic* topic = findTopic(topicName);
    if (!topic) return false;
    topic->addFilter(std::move(filter));
    return true;
}


Subscriber* PubSubSystem::addSubscriber(const std::string& name) {
    std::string id = generateSubscriberId();
    auto sub = std::make_unique<Subscriber>(id, name);
    Subscriber* raw = sub.get();
    {
        std::lock_guard<std::mutex> lock(subscribersMutex_);
        subscribers_.emplace(id, std::move(sub));
    }
    return raw;
}

void PubSubSystem::removeSubscriber(const std::string& subscriberId) {
    {
        std::lock_guard<std::mutex> tlock(topicsMutex_);
        for (auto& [name, topic] : topics_) {
            topic->removeSubscriber(subscriberId);
        }
    }
    std::lock_guard<std::mutex> slock(subscribersMutex_);
    subscribers_.erase(subscriberId);
}

Subscriber* PubSubSystem::findSubscriber(const std::string& subscriberId) const {
    std::lock_guard<std::mutex> lock(subscribersMutex_);
    auto it = subscribers_.find(subscriberId);
    return (it != subscribers_.end()) ? it->second.get() : nullptr;
}

bool PubSubSystem::subscribe(const std::string& subscriberId, const std::string& topicName) {
    Topic* topic = findTopic(topicName);
    Subscriber* sub = findSubscriber(subscriberId);
    if (!topic || !sub) return false;
    topic->addSubscriber(sub);
    return true;
}

bool PubSubSystem::unsubscribe(const std::string& subscriberId, const std::string& topicName) {
    Topic* topic = findTopic(topicName);
    if (!topic) return false;
    topic->removeSubscriber(subscriberId);
    return true;
}

bool PubSubSystem::publish(const std::string& topicName, const std::string& content, Priority priority) {
    Topic* topic = findTopic(topicName);
    if (!topic || !topic->isActive()) return false;

    Message message(topicName, content, priority);
    topic->publishMessage(message, pool_);
    return true;
}

void PubSubSystem::waitForCompletion() {
    pool_.waitForCompletion();
}

void PubSubSystem::displayTopics() const {
    std::lock_guard<std::mutex> lock(topicsMutex_);
    std::cout << "\n=== Available Topics ===\n";
    for (const auto& [name, topic] : topics_) {
        topic->displayInfo();
        std::cout << "------------------------\n";
    }
}

void PubSubSystem::displaySubscribers() const {
    std::lock_guard<std::mutex> lock(subscribersMutex_);
    std::cout << "\n=== Registered Subscribers ===\n";
    for (const auto& [id, sub] : subscribers_) {
        sub->displayInfo();
        std::cout << "------------------------\n";
    }
}

void PubSubSystem::displaySubscriberMessages(const std::string& subscriberId) {
    Subscriber* sub = findSubscriber(subscriberId);
    if (sub) sub->displayMessages();
}

std::string PubSubSystem::generateSubscriberId() {
    return "SUB" + std::to_string(idCounter_.fetch_add(1));
}