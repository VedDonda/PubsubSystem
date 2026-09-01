#include "PriorityFilter.hpp"

PriorityFilter::PriorityFilter(Priority minPriority)
    : minPriority_(minPriority) {}

bool PriorityFilter::allow(const Message& msg) const {
    return static_cast<int>(msg.getPriority()) >= static_cast<int>(minPriority_);
}

std::string PriorityFilter::name() const {
    auto pStr = [](Priority p) -> std::string {
        switch(p) {
            case Priority::LOW:      return "LOW";
            case Priority::NORMAL:   return "NORMAL";
            case Priority::HIGH:     return "HIGH";
            case Priority::CRITICAL: return "CRITICAL";
        }
        return "UNKNOWN";
    };
    return "PriorityFilter(min=" + pStr(minPriority_) + ")";
}

void PriorityFilter::setPriority(Priority minPriority) {
    minPriority_ = minPriority;
}
