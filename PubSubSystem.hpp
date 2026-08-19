#ifndef PUB_SUB_SYSTEM_HPP
#define PUB_SUB_SYSTEM_HPP

#include <string>
#include <unordered_map>
#include <memory>
#include <mutex>
#include <atomic>
#include "Topic.hpp"
#include "Subscriber.hpp"
#include "IMessageFilter.hpp"
#include "ThreadPool.hpp"

class PubSubSystem {
public:
    explicit PubSubSystem(size_t threadCount = std::thread::hardware_concurrency());
    ~PubSubSystem() = default;

    Topic* createTopic(const std::string& name, const std::string& description);
    void removeTopic(const std::string& topicName);
    Topic* findTopic(const std::string& topicName) const;

    bool addTopicFilter(const std::string& topicName, std::unique_ptr<IMessageFilter> filter);

    Subscriber* addSubscriber(const std::string& name);
    void removeSubscriber(const std::string& subscriberId);
    Subscriber* findSubscriber(const std::string& subscriberId) const;

    bool subscribe(const std::string& subscriberId, const std::string& topicName);
    bool unsubscribe(const std::string& subscriberId, const std::string& topicName);

    bool publish(const std::string& topicName, const std::string& content, Priority priority = Priority::NORMAL);

    void waitForCompletion();

    void displayTopics() const;
    void displaySubscribers() const;
    void displaySubscriberMessages(const std::string& subscriberId);

private:
    std::string generateSubscriberId();

    ThreadPool pool_;

    mutable std::mutex topicsMutex_;
    std::unordered_map<std::string, std::unique_ptr<Topic>> topics_;

    mutable std::mutex subscribersMutex_;
    std::unordered_map<std::string, std::unique_ptr<Subscriber>> subscribers_;

    std::atomic<int> idCounter_{1};
};

#endif