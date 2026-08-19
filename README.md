# Publish-Subscribe Messaging System in C++

A custom implementation of the Publish-Subscribe (Pub/Sub) messaging pattern built from the ground up in C++. The project demonstrates core object-oriented design principles including interfaces, polymorphism, manual memory management, and the Observer design pattern.

---

## Overview

The system allows callers to post messages to named topics and delivers those messages asynchronously to all registered subscribers of that topic. All components — topics, subscribers, and the central broker — are designed as independent, loosely coupled entities managed through a single orchestrating class.

The project ships with two entry points: an automated demo (`PubSubDemo.cpp`) and a fully interactive CLI application (`InteractiveMain.cpp`) that allows runtime creation and management of all entities.

---

## Tech Stack

| Category | Technology |
|---|---|
| Language | C++ |
| Paradigm | Object-Oriented Programming |
| Design Patterns | Observer, Interface Abstraction |
| Memory Management | Manual (RAII via destructor) |
| Standard Libraries | `<vector>`, `<string>`, `<algorithm>`, `<ctime>`, `<thread>`, `<chrono>` |
| Build | g++ |

---

## Architecture

The system is composed of five distinct classes across separate translation units:

```
PubSubSystem  (Broker / Orchestrator)
├── Topic[]              - named channels; hold a list of Subscriber pointers
│   └── publishMessage() - iterates subscribers and calls onMessage()
└── Subscriber[]         - concrete ISubscriber; stores received messages in a local queue
    └── messageQueue     - vector<Message> accumulated per subscriber
```

### Class Responsibilities

| Class / Interface | File | Responsibility |
|---|---|---|
| `ISubscriber` | `ISubscriber.hpp` | Abstract interface declaring `onMessage()`, `getId()`, `getName()` as pure virtual methods |
| `Message` | `Message.hpp / .cpp` | Immutable value object holding topic name, content, and a `std::time_t` timestamp |
| `Topic` | `Topic.hpp / .cpp` | Named channel; maintains a `vector<Subscriber*>` and fans out messages on publish |
| `Subscriber` | `Subscriber.hpp / .cpp` | Implements `ISubscriber`; accumulates received messages in an internal queue |
| `PubSubSystem` | `PubSubSystem.hpp / .cpp` | Central broker; owns all `Topic*` and `Subscriber*` objects; handles lifecycle, ID generation, and lookup |

---

## Key Design Decisions

**Interface-Based Subscriber Contract**
`ISubscriber` is a pure abstract class with virtual destructor, ensuring any class can be plugged into the system as a subscriber without modifying existing code. This enables future extension (e.g., network subscribers, logging subscribers) through polymorphism rather than modification.

**Manual Memory Management with RAII**
`PubSubSystem`'s destructor iterates both the `topics` and `subscribers` vectors and explicitly deletes each heap-allocated object. Subscribers are also unlinked from all topics before deletion to prevent dangling pointers.

**Auto-Generated Subscriber IDs**
An internal counter (`subscriberIdCounter`) generates sequential string IDs in the format `SUB1`, `SUB2`, etc. This decouples identity from name and allows multiple subscribers with identical display names.

**Active/Inactive State**
Both `Topic` and `Subscriber` maintain an `active` boolean flag. The `PubSubSystem::publish()` method checks `topic->isActive()` before delivering any message, providing a clean enable/disable mechanism without removing the entity.

---

## Features

- Dynamic runtime creation and deletion of topics and subscribers
- Many-to-many subscription: one subscriber can follow multiple topics; one topic can have many subscribers
- Message timestamping using `std::time_t`
- Per-subscriber message queue with display and clear operations
- Subscribe and unsubscribe operations at runtime
- Input-validated interactive CLI with a menu-driven interface
- Clean resource deallocation on exit via the destructor

---

## Project Structure

```
Pub-Sub-System/
├── ISubscriber.hpp          # Abstract subscriber interface
├── Message.hpp / .cpp       # Message value object
├── Topic.hpp / .cpp         # Topic (channel) class
├── Subscriber.hpp / .cpp    # Concrete subscriber implementation
├── PubSubSystem.hpp / .cpp  # Central broker and orchestrator
├── PubSubDemo.cpp           # Automated end-to-end demonstration
└── InteractiveMain.cpp      # Menu-driven interactive CLI
```

---

## Build and Run

**Compile the automated demo:**
```bash
g++ -o pubsub_demo PubSubDemo.cpp PubSubSystem.cpp Topic.cpp Subscriber.cpp Message.cpp ContentFilter.cpp PriorityFilter.cpp ThreadPool.cpp
./pubsub_demo
```

**Compile the interactive CLI:**
```bash
g++ -o pubsub_interactive InteractiveMain.cpp PubSubSystem.cpp Topic.cpp Subscriber.cpp Message.cpp ContentFilter.cpp PriorityFilter.cpp ThreadPool.cpp
./pubsub_interactive
```

---

## Sample Interaction (Interactive Mode)

```
========== PUB-SUB SYSTEM ==========
  1. Create Topic
  2. Add Subscriber
  3. Subscribe to Topic
  4. Unsubscribe from Topic
  5. Publish Message
  6. View Subscriber Messages
  7. View All Topics
  8. View All Subscribers
  9. Exit
====================================
Choose: 1
  Topic name: Technology
  Description: Tech news and updates
  [OK] Topic "Technology" created.

Choose: 2
  Subscriber name: Alice
  [OK] Subscriber "Alice" created with ID: SUB1

Choose: 3
  Subscriber ID (e.g. SUB1): SUB1
  Topic name: Technology
  [OK] SUB1 subscribed to "Technology".

Choose: 5
  Topic name: Technology
  Message content: New AI breakthrough announced.
  [OK] Message published to "Technology" - delivered to all subscribers.
```