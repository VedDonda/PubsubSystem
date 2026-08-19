#include "PubSubSystem.hpp"
#include <iostream>
#include <string>
#include <limits>

void printMenu() {
    std::cout << "\n========== PUB-SUB SYSTEM ==========\n";
    std::cout << "  1.  Create Topic\n";
    std::cout << "  2.  Add Subscriber\n";
    std::cout << "  3.  Subscribe to Topic\n";
    std::cout << "  4.  Unsubscribe from Topic\n";
    std::cout << "  5.  Publish Message (NORMAL priority)\n";
    std::cout << "  6.  Publish Message (HIGH priority)\n";
    std::cout << "  7.  Publish Message (CRITICAL priority)\n";
    std::cout << "  8.  View Subscriber Messages\n";
    std::cout << "  9.  View All Topics\n";
    std::cout << "  10. View All Subscribers\n";
    std::cout << "  11. Exit\n";
    std::cout << "=====================================\n";
    std::cout << "Choose: ";
}

int main() {
    PubSubSystem system;
    int choice;

    std::cout << "Welcome to the Interactive Pub-Sub System!\n";
    std::cout << "Non-blocking publish with concurrent dispatch via ThreadPool.\n";

    while (true) {
        printMenu();

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "[!] Invalid input. Enter a number 1-11.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 11) {
            std::cout << "Waiting for pending dispatch tasks...\n";
            system.waitForCompletion();
            std::cout << "Shutting down. All resources cleaned up automatically.\n";
            break;
        }

        std::string name, desc, id, topicName, content;

        switch (choice) {
            case 1: {
                std::cout << "  Topic name: ";
                std::getline(std::cin, name);
                std::cout << "  Description: ";
                std::getline(std::cin, desc);

                Topic* t = system.createTopic(name, desc);
                if (t) std::cout << "  [OK] Topic \"" << name << "\" created.\n";
                else   std::cout << "  [!] Topic \"" << name << "\" already exists.\n";
                break;
            }

            case 2: {
                std::cout << "  Subscriber name: ";
                std::getline(std::cin, name);

                Subscriber* s = system.addSubscriber(name);
                std::cout << "  [OK] Subscriber \"" << name
                          << "\" created with ID: " << s->getId() << "\n";
                std::cout << "  (Remember this ID for subscribe/view operations)\n";
                break;
            }

            case 3: {
                std::cout << "  Subscriber ID (e.g. SUB1): ";
                std::getline(std::cin, id);
                std::cout << "  Topic name: ";
                std::getline(std::cin, topicName);

                if (system.subscribe(id, topicName))
                    std::cout << "  [OK] " << id << " subscribed to \"" << topicName << "\".\n";
                else
                    std::cout << "  [!] Failed. Check subscriber ID and topic name.\n";
                break;
            }

            case 4: {
                std::cout << "  Subscriber ID: ";
                std::getline(std::cin, id);
                std::cout << "  Topic name: ";
                std::getline(std::cin, topicName);

                if (system.unsubscribe(id, topicName))
                    std::cout << "  [OK] " << id << " unsubscribed from \"" << topicName << "\".\n";
                else
                    std::cout << "  [!] Failed. Topic not found.\n";
                break;
            }

            case 5:
            case 6:
            case 7: {
                Priority p = (choice == 5) ? Priority::NORMAL
                           : (choice == 6) ? Priority::HIGH
                                           : Priority::CRITICAL;
                std::cout << "  Topic name: ";
                std::getline(std::cin, topicName);
                std::cout << "  Message content: ";
                std::getline(std::cin, content);

                if (system.publish(topicName, content, p)) {
                    std::cout << "  [OK] Message enqueued for \"" << topicName
                              << "\" (dispatching asynchronously).\n";
                } else {
                    std::cout << "  [!] Failed. Topic not found or inactive.\n";
                }
                break;
            }

            case 8: {
                std::cout << "  Subscriber ID: ";
                std::getline(std::cin, id);
                system.waitForCompletion();
                system.displaySubscriberMessages(id);
                break;
            }

            case 9:
                system.displayTopics();
                break;

            case 10:
                system.displaySubscribers();
                break;

            default:
                std::cout << "  [!] Invalid choice (1-11).\n";
        }
    }

    return 0;
}
