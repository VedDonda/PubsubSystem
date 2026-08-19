#include "Message.hpp"
#include <iostream>

Message::Message(std::string topic, std::string content, Priority priority)
    : topic_(std::move(topic)), content_(std::move(content)), priority_(priority) {
    timestamp_ = std::time(nullptr);
}

std::string Message::getTopic()     const { return topic_;   }
std::string Message::getContent()   const { return content_; }
std::time_t Message::getTimestamp() const { return timestamp_; }
Priority    Message::getPriority()  const { return priority_; }

std::string Message::priorityStr() const {
    switch (priority_) {
        case Priority::LOW:      return "LOW";
        case Priority::NORMAL:   return "NORMAL";
        case Priority::HIGH:     return "HIGH";
        case Priority::CRITICAL: return "CRITICAL";
    }
    return "UNKNOWN";
}

void Message::displayInfo() const {
    std::cout << "Topic    : " << topic_            << "\n";
    std::cout << "Priority : " << priorityStr()     << "\n";
    std::cout << "Content  : " << content_          << "\n";
    std::cout << "Time     : " << std::ctime(&timestamp_);
}