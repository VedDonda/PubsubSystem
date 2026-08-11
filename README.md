# Publisher-Subscriber (Pub-Sub) System

## Overview

A low-level design implementation of the Publisher-Subscriber messaging pattern in C++. The system decouples message producers (publishers) from message consumers (subscribers) through a topic-based routing mechanism.

---

## Requirements

1. Publishers must be able to publish messages to named topics.
2. Subscribers must be able to subscribe to one or more topics and receive all messages published to those topics.
3. The system must support multiple concurrent publishers and subscribers.
4. Messages must be delivered to all active subscribers of a topic at the time of publishing.
5. Subscribers must be able to dynamically subscribe and unsubscribe from topics at runtime.
6. The system must maintain per-subscriber message history.

---

## Architecture

### Classes

| Class | Responsibility |
|---|---|
| `Message` | Represents a single message unit containing the topic name and message content. |
| `Topic` | Manages a named channel. Maintains a list of active subscribers and broadcasts messages to all of them upon publish. |
| `Subscriber` | Represents a consumer identified by a unique auto-generated ID. Stores all received messages internally. |
| `PubSubSystem` | Central coordinator. Manages topic lifecycle, subscriber registration, and routes publish/subscribe/unsubscribe operations. |
| `PubSubDemo` | Entry point demonstrating system usage with multiple topics and subscribers. |

---

## Key Design Decisions

- **Unique Subscriber IDs**: Each subscriber is assigned an auto-incremented ID (e.g., `SUB1`, `SUB2`) at registration time to avoid naming conflicts.
- **Topic Isolation**: Topics are independent entities. Removing a subscriber from one topic does not affect their subscriptions to other topics.
- **Ownership Management**: The `PubSubSystem` owns all heap-allocated `Topic` and `Subscriber` objects and is responsible for their cleanup on destruction.
- **Duplicate Prevention**: Attempting to create a topic with an already existing name returns `nullptr` without modifying the system state.

---

## How to Build and Run

```bash
g++ -std=c++17 Message.cpp Topic.cpp Subscriber.cpp PubSubSystem.cpp PubSubDemo.cpp -o pubsub
./pubsub
```

---

## Example Usage

```cpp
PubSubSystem system;

Topic* tech = system.createTopic("Technology", "Tech news and updates");

Subscriber* john = system.addSubscriber("John");
Subscriber* alice = system.addSubscriber("Alice");

system.subscribe(john->getId(), "Technology");
system.subscribe(alice->getId(), "Technology");

system.publish("Technology", "New AI breakthrough announced.");

system.displaySubscriberMessages(john->getId());
system.displaySubscriberMessages(alice->getId());

system.unsubscribe(john->getId(), "Technology");
```