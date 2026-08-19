#include "Subscriber.hpp"
#include <iostream>

Subscriber::Subscriber(std::string id, std::string name) : id_(std::move(id)), name_(std::move(name)), active_(true) {}

std::string Subscriber::getId() const { return id_; }
std::string Subscriber::getName() const { return name_; }
bool Subscriber::isActive() const { return active_; }
void Subscriber::setActive(bool status) { active_ = status; }

void Subscriber::onMessage(const Message& message) {
    if (!active_) return;
    std::lock_guard<std::mutex> lock(messageMutex_);
    messageQueue_.push_back(message);
}

size_t Subscriber::messageCount() const {
    std::lock_guard<std::mutex> lock(messageMutex_);
    return messageQueue_.size();
}

void Subscriber::displayMessages() {
    std::lock_guard<std::mutex> lock(messageMutex_);
    std::cout << "\nMessages for " << name_ << " (ID: " << id_ << "):\n";
    if (messageQueue_.empty()) {
        std::cout << "  No new messages.\n";
        return;
    }
    for (const auto& msg : messageQueue_) {
        std::cout << "  ";
        msg.displayInfo();
        std::cout << "  ------------------------\n";
    }
    std::cout << "  (" << messageQueue_.size() << " messages drained)\n";
    messageQueue_.clear();
}

void Subscriber::clearMessages() {
    std::lock_guard<std::mutex> lock(messageMutex_);
    messageQueue_.clear();
}

void Subscriber::displayInfo() const {
    std::lock_guard<std::mutex> lock(messageMutex_);
    std::cout << "Subscriber : " << name_ << " (ID: " << id_ << ")\n";
    std::cout << "Status     : " << (active_ ? "Active" : "Inactive") << "\n";
    std::cout << "Messages   : " << messageQueue_.size() << " pending\n";
}
