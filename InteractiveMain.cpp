#include "PubSubSystem.hpp"
#include "PriorityFilter.hpp"
#include "ContentFilter.hpp"
#include <iostream>
#include <string>
#include <limits>
#include <memory>

void printMenu() {
    std::cout << "\n========== PUB-SUB SYSTEM ==========\n";
    std::cout << "  1.  Create Topic\n";
    std::cout << "  2.  Add Subscriber\n";
    std::cout << "  3.  Subscribe to Topic\n";
    std::cout << "  4.  Unsubscribe from Topic\n";
    std::cout << "  5.  Publish Message\n";
    std::cout << "  6.  Add / Update Filter on Topic\n";
    std::cout << "  7.  Clear All Filters from Topic\n";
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

            case 5: {
                std::cout << "  Topic name: ";
                std::getline(std::cin, topicName);
                std::cout << "  Message content: ";
                std::getline(std::cin, content);

                std::cout << "  Select priority:\n";
                std::cout << "    1. LOW\n";
                std::cout << "    2. NORMAL\n";
                std::cout << "    3. HIGH\n";
                std::cout << "    4. CRITICAL\n";
                std::cout << "  Choice: ";

                int pChoice;
                if (!(std::cin >> pChoice) || pChoice < 1 || pChoice > 4) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "  [!] Invalid priority. Message not published.\n";
                    break;
                }
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                Priority p = (pChoice == 1) ? Priority::LOW
                           : (pChoice == 2) ? Priority::NORMAL
                           : (pChoice == 3) ? Priority::HIGH
                                            : Priority::CRITICAL;

                if (system.publish(topicName, content, p)) {
                    const char* pLabel = (p == Priority::LOW)    ? "LOW"
                                       : (p == Priority::NORMAL) ? "NORMAL"
                                       : (p == Priority::HIGH)   ? "HIGH"
                                                                  : "CRITICAL";
                    std::cout << "  [OK] Message enqueued for \"" << topicName
                              << "\" with " << pLabel
                              << " priority (dispatching asynchronously).\n";
                } else {
                    std::cout << "  [!] Failed. Topic not found or inactive.\n";
                }
                break;
            }

            case 6: {
                std::cout << "  Topic name: ";
                std::getline(std::cin, topicName);

                Topic* t = system.findTopic(topicName);
                if (!t) {
                    std::cout << "  [!] Topic \"" << topicName << "\" not found.\n";
                    break;
                }

                std::cout << "  Filter type:\n";
                std::cout << "    1. Priority Filter  (drop messages below a minimum priority)\n";
                std::cout << "    2. Content Filter   (ban a keyword)\n";
                std::cout << "  Choose filter type: ";

                int fType;
                if (!(std::cin >> fType) || fType < 1 || fType > 2) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "  [!] Invalid choice.\n";
                    break;
                }
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                if (fType == 1) {
                    std::cout << "  Minimum priority to allow through:\n";
                    std::cout << "    1. LOW      (allow everything)\n";
                    std::cout << "    2. NORMAL   (block LOW)\n";
                    std::cout << "    3. HIGH     (block LOW + NORMAL)\n";
                    std::cout << "    4. CRITICAL (block all except CRITICAL)\n";
                    std::cout << "  Choice: ";

                    int pChoice;
                    if (!(std::cin >> pChoice) || pChoice < 1 || pChoice > 4) {
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cout << "  [!] Invalid priority.\n";
                        break;
                    }
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                    Priority minP = (pChoice == 1) ? Priority::LOW
                                  : (pChoice == 2) ? Priority::NORMAL
                                  : (pChoice == 3) ? Priority::HIGH
                                                   : Priority::CRITICAL;

                    auto filters = t->getFilters();
                    PriorityFilter* existing = nullptr;
                    for (auto* f : filters) {
                        if (auto* pf = dynamic_cast<PriorityFilter*>(f)) {
                            existing = pf;
                            break;
                        }
                    }

                    if (existing) {
                        existing->setPriority(minP);
                    } else {
                        t->addFilter(std::make_unique<PriorityFilter>(minP));
                    }

                    const char* label = (minP == Priority::LOW)    ? "LOW"
                                       : (minP == Priority::NORMAL) ? "NORMAL"
                                       : (minP == Priority::HIGH)   ? "HIGH"
                                                                     : "CRITICAL";
                    std::cout << "  [OK] Priority filter set on \"" << topicName
                              << "\": only " << label << " and above will be delivered.\n";

                } else {
                    std::cout << "  Banned keyword to add: ";
                    std::string keyword;
                    std::getline(std::cin, keyword);

                    auto filters = t->getFilters();
                    ContentFilter* existing = nullptr;
                    for (auto* f : filters) {
                        if (auto* cf = dynamic_cast<ContentFilter*>(f)) {
                            existing = cf;
                            break;
                        }
                    }

                    if (existing) {
                        existing->addKeyword(keyword);
                    } else {
                        t->addFilter(std::make_unique<ContentFilter>(keyword));
                    }

                    std::cout << "  [OK] Keyword \"" << keyword
                              << "\" added to content filter on \"" << topicName << "\".\n";
                }
                break;
            }

            case 7: {
                std::cout << "  Topic name: ";
                std::getline(std::cin, topicName);

                Topic* t = system.findTopic(topicName);
                if (t) {
                    t->clearFilters();
                    std::cout << "  [OK] All filters cleared from \"" << topicName << "\".\n";
                } else {
                    std::cout << "  [!] Topic \"" << topicName << "\" not found.\n";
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
