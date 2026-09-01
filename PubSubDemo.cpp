#include "PubSubSystem.hpp"
#include "ContentFilter.hpp"
#include "PriorityFilter.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>

static void banner(const std::string& title) {
    std::cout << "\n============================================\n";
    std::cout << "  " << title << "\n";
    std::cout << "============================================\n";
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

    banner("2. ContentFilter Strategy & Updating");

    Topic* news = system.createTopic("News", "General news");
    Subscriber* carol = system.addSubscriber("Carol");
    system.subscribe(carol->getId(), "News");

    system.addTopicFilter("News", std::make_unique<ContentFilter>("spam"));
    std::cout << "[Filter] ContentFilter(\"spam\") attached to News topic.\n";

    Topic* newsTopic = system.findTopic("News");
    for (auto* f : newsTopic->getFilters()) {
        if (auto* cf = dynamic_cast<ContentFilter*>(f)) {
            cf->addKeyword("scam");
            std::cout << "[Filter] ContentFilter updated with \"scam\" keyword.\n";
            break;
        }
    }

    system.publish("News", "Breaking: Scientists discover water on Mars!");  
    system.publish("News", "SPAM: Click here to win a prize!!!");            
    system.publish("News", "This is a scam do not click!");            
    system.publish("News", "Election results announced.", Priority::HIGH);   

    system.waitForCompletion();

    std::cout << "\n[Carol's messages]\n";
    system.displaySubscriberMessages(carol->getId());

    banner("3. PriorityFilter Strategy & Updating");

    Topic* alerts = system.createTopic("Alerts", "High-priority alerts only");
    Subscriber* dave = system.addSubscriber("Dave");
    system.subscribe(dave->getId(), "Alerts");

    system.addTopicFilter("Alerts", std::make_unique<PriorityFilter>(Priority::NORMAL));
    std::cout << "[Filter] PriorityFilter(min=NORMAL) attached to Alerts topic.\n";

    Topic* alertsTopic = system.findTopic("Alerts");
    for (auto* f : alertsTopic->getFilters()) {
        if (auto* pf = dynamic_cast<PriorityFilter*>(f)) {
            pf->setPriority(Priority::HIGH);
            std::cout << "[Filter] PriorityFilter updated to min=HIGH.\n";
            break;
        }
    }

    system.publish("Alerts", "Info: System running normally.",  Priority::LOW);      
    system.publish("Alerts", "Info: Scheduled maintenance.",   Priority::NORMAL);   
    system.publish("Alerts", "Warning: High CPU usage!",       Priority::HIGH);     
    system.publish("Alerts", "CRITICAL: Server is down!!!",    Priority::CRITICAL); 

    system.waitForCompletion();

    std::cout << "\n[Dave's messages]\n";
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

    std::cout << "[Test] Done. Displaying all subscribers:\n";
    system.displaySubscribers();

    banner("5. Unsubscribe + Re-publish");

    system.unsubscribe(john->getId(), "Weather");
    std::cout << "[Info] John unsubscribed from Weather.\n";

    system.publish("Weather", "Storm warning!", Priority::CRITICAL);
    system.waitForCompletion();

    std::cout << "\n[John's Weather messages]\n";
    system.displaySubscriberMessages(john->getId());

    banner("6. Clear Filters");
    std::cout << "[Action] Clearing all filters from 'Alerts' topic...\n";
    if (Topic* t = system.findTopic("Alerts")) {
        t->clearFilters();
    }
    system.publish("Alerts", "LOW PRIORITY WARNING: This should now pass!", Priority::LOW);
    system.waitForCompletion();
    std::cout << "\n[Dave's messages after clearing filters]\n";
    system.displaySubscriberMessages(dave->getId());

    banner("7. System State");
    system.displayTopics();

    std::cout << "\n[System] Shutting down.\n";
    return 0;
}