#include "PubSubSystem.hpp"
#include "ContentFilter.hpp"
#include "PriorityFilter.hpp"
#include <iostream>
#include <thread>
#include <chrono>

static void banner(const std::string& title) {
    std::cout << "\n╔══════════════════════════════════════════╗\n";
    std::cout << "║  " << title;
    for (int i = (int)title.size(); i < 40; ++i) std::cout << ' ';
    std::cout << "║\n";
    std::cout << "╚══════════════════════════════════════════╝\n";
}

int main() {
    PubSubSystem system;
    std::cout << "[System] PubSubSystem started.\n";

    banner("1. Basic Concurrent Dispatch");

    Topic* tech    = system.createTopic("Technology", "Tech news and updates");
    Topic* sports  = system.createTopic("Sports",     "Sports news and scores");
    Topic* weather = system.createTopic("Weather",    "Weather updates");
    (void)tech; (void)sports; (void)weather;   

    Subscriber* john  = system.addSubscriber("John");
    Subscriber* alice = system.addSubscriber("Alice");
    Subscriber* bob   = system.addSubscriber("Bob");

    std::cout << "[IDs] John=" << john->getId()
              << "  Alice=" << alice->getId()
              << "  Bob=" << bob->getId() << "\n";

    system.subscribe(john->getId(),  "Technology");
    system.subscribe(john->getId(),  "Weather");
    system.subscribe(alice->getId(), "Sports");
    system.subscribe(bob->getId(),   "Technology");
    system.subscribe(bob->getId(),   "Sports");

    std::cout << "\n[Publish] Dispatching 3 messages (non-blocking)...\n";

    system.publish("Technology", "New AI breakthrough!", Priority::HIGH);
    system.publish("Sports",     "Team A wins championship!");
    system.publish("Weather",    "Sunny weather expected", Priority::LOW);

    std::cout << "[Publish] All publish() calls returned. Waiting for dispatch...\n";
    system.waitForCompletion();

    std::cout << "\n[Messages received]\n";
    system.displaySubscriberMessages(john->getId());
    system.displaySubscriberMessages(alice->getId());
    system.displaySubscriberMessages(bob->getId());


    banner("2. ContentFilter Strategy");

    Topic* news = system.createTopic("News", "General news");
    Subscriber* carol = system.addSubscriber("Carol");
    system.subscribe(carol->getId(), "News");

    system.addTopicFilter("News",
        std::make_unique<ContentFilter>("spam"));

    std::cout << "[Filter] ContentFilter(\"spam\") attached to News topic.\n";

    system.publish("News", "Breaking: Scientists discover water on Mars!");  
    system.publish("News", "SPAM: Click here to win a prize!!!");            
    system.publish("News", "Election results announced.", Priority::HIGH);   

    system.waitForCompletion();

    std::cout << "\n[Carol's messages — 'SPAM' message should be absent]\n";
    system.displaySubscriberMessages(carol->getId());

    banner("3. PriorityFilter Strategy");

    Topic* alerts = system.createTopic("Alerts", "High-priority alerts only");
    Subscriber* dave = system.addSubscriber("Dave");
    system.subscribe(dave->getId(), "Alerts");

    system.addTopicFilter("Alerts",
        std::make_unique<PriorityFilter>(Priority::HIGH));

    std::cout << "[Filter] PriorityFilter(min=HIGH) attached to Alerts topic.\n";

    system.publish("Alerts", "Info: System running normally.",  Priority::LOW);      
    system.publish("Alerts", "Info: Scheduled maintenance.",   Priority::NORMAL);   
    system.publish("Alerts", "Warning: High CPU usage!",       Priority::HIGH);     
    system.publish("Alerts", "CRITICAL: Server is down!!!",    Priority::CRITICAL); 

    system.waitForCompletion();

    std::cout << "\n[Dave's messages — only HIGH/CRITICAL should appear]\n";
    system.displaySubscriberMessages(dave->getId());

    banner("4. Atomic ID Generation Stress Test");

    std::cout << "[Test] Adding 20 subscribers concurrently from 4 threads...\n";
    std::vector<std::thread> threads;
    for (int t = 0; t < 4; ++t) {
        threads.emplace_back([&system, t]() {
            for (int i = 0; i < 5; ++i) {
                system.addSubscriber("StressUser_" + std::to_string(t * 5 + i));
            }
        });
    }
    for (auto& th : threads) th.join();

    std::cout << "[Test] Done. Displaying all subscribers (IDs must be unique):\n";
    system.displaySubscribers();

    banner("5. Unsubscribe + Re-publish");

    system.unsubscribe(john->getId(), "Weather");
    std::cout << "[Info] John unsubscribed from Weather.\n";

    system.publish("Weather", "Storm warning!", Priority::CRITICAL);
    system.waitForCompletion();

    std::cout << "\n[John's Weather messages — should be empty]\n";
    system.displaySubscriberMessages(john->getId());

    banner("6. System State");
    system.displayTopics();

    std::cout << "\n[System] Shutting down — unique_ptr cleanup is automatic.\n";
    return 0;
}