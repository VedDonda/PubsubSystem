#ifndef PRIORITYFILTER_HPP
#define PRIORITYFILTER_HPP

#include "IMessageFilter.hpp"

class PriorityFilter : public IMessageFilter {
public:
    explicit PriorityFilter(Priority minPriority);

    bool allow(const Message& msg) const override;
    std::string name() const override;

    void setPriority(Priority minPriority);

private:
    Priority minPriority_;
};

#endif
