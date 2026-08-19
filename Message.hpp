#ifndef MESSAGE_HPP
#define MESSAGE_HPP

#include <string>
#include <ctime>

enum class Priority { LOW = 0, NORMAL = 1, HIGH = 2, CRITICAL = 3 };

class Message {
private:
    std::string topic_;
    std::string content_;
    std::time_t timestamp_;
    Priority    priority_;

public:
    Message(std::string topic, std::string content,
            Priority priority = Priority::NORMAL);

    std::string getTopic()     const;
    std::string getContent()   const;
    std::time_t getTimestamp() const;
    Priority    getPriority()  const;

    std::string priorityStr()  const; 
    void displayInfo()         const;
};

#endif