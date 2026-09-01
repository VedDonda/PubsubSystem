#include "Topic.hpp"
#include <iostream>
#include <algorithm>

Topic::Topic(std::string name, std::string description)
    : name_(std::move(name)), description_(std::move(description)), active_(true) {}

std::string Topic::getName() const { return name_; }
std::string Topic::getDescription() const { return description_; }
bool Topic::isActive() const { return active_; }

void Topic::addSubscriber(ISubscriber *subscriber){
    if (!subscriber)
        return;
    std::lock_guard<std::mutex> lock(subscribersMutex_);
    auto it = std::find(subscribers_.begin(), subscribers_.end(), subscriber);
    if (it == subscribers_.end()){
        subscribers_.push_back(subscriber);
    }
}

void Topic::removeSubscriber(const std::string &subscriberId) {
    std::lock_guard<std::mutex> lock(subscribersMutex_);
    auto it = std::find_if(subscribers_.begin(), subscribers_.end(),
                           [&subscriberId](ISubscriber *s)
                           { return s->getId() == subscriberId; });
    if (it != subscribers_.end()){
        subscribers_.erase(it);
    }
}

size_t Topic::subscriberCount() const {
    std::lock_guard<std::mutex> lock(subscribersMutex_);
    return subscribers_.size();
}

void Topic::publishMessage(const Message &message, ThreadPool &pool){
    if (!active_)
        return;

    std::vector<ISubscriber *> snapshot;
    {
        std::lock_guard<std::mutex> lock(subscribersMutex_);
        snapshot = subscribers_;
    }

    if (!passesFilters(message)) {
        std::cout << "[Filter] Message dropped on topic \"" << name_ << "\": \"" << message.getContent() << "\"\n";
        return;
    }

    for (ISubscriber *sub : snapshot){
        pool.enqueue([sub, message]() { sub->onMessage(message); });
    }
}

void Topic::addFilter(std::unique_ptr<IMessageFilter> filter){
    std::lock_guard<std::mutex> lock(filtersMutex_);
    filters_.push_back(std::move(filter));
}

void Topic::clearFilters(){
    std::lock_guard<std::mutex> lock(filtersMutex_);
    filters_.clear();
}

std::vector<IMessageFilter*> Topic::getFilters() const {
    std::lock_guard<std::mutex> lock(filtersMutex_);
    std::vector<IMessageFilter*> res;
    for (const auto& f : filters_) {
        res.push_back(f.get());
    }
    return res;
}

bool Topic::passesFilters(const Message &msg) const{
    std::lock_guard<std::mutex> lock(filtersMutex_);
    for (const auto &f : filters_){
        if (!f->allow(msg))
            return false;
    }
    return true;
}

void Topic::setActive(bool status) { active_ = status; }

void Topic::displayInfo() const{
    std::lock_guard<std::mutex> lock(subscribersMutex_);
    std::cout << "Topic      : " << name_ << "\n";
    std::cout << "Description: " << description_ << "\n";
    std::cout << "Status     : " << (active_ ? "Active" : "Inactive") << "\n";
    std::cout << "Subscribers: " << subscribers_.size() << "\n";
    {
        std::lock_guard<std::mutex> flock(filtersMutex_);
        std::cout << "Filters    : " << filters_.size() << "\n";
    }
}