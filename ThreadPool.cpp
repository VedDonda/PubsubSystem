#include "ThreadPool.hpp"

ThreadPool::ThreadPool(size_t numThreads){
    size_t n = (numThreads > 0) ? numThreads : 1;
    workers_.reserve(n);
    for (size_t i = 0; i < n; ++i){
        workers_.emplace_back(&ThreadPool::workerLoop, this);
    }
}

ThreadPool::~ThreadPool(){
    {
        std::unique_lock<std::mutex> lock(queueMutex_);
        stop_ = true;
    }
    taskCV_.notify_all();
    for (auto &t : workers_){
        if (t.joinable()){
            t.join();
        }
    }
}

void ThreadPool::enqueue(std::function<void()> task){
    {
        std::unique_lock<std::mutex> lock(queueMutex_);
        ++activeTasks_;
        taskQueue_.push(std::move(task));
    }
    taskCV_.notify_one();
}

void ThreadPool::waitForCompletion(){
    std::unique_lock<std::mutex> lock(queueMutex_);
    doneCV_.wait(lock, [this]()
                 { return taskQueue_.empty() && activeTasks_.load() == 0; });
}

void ThreadPool::workerLoop(){
    while (true){
        std::function<void()> task;
        {
            std::unique_lock<std::mutex> lock(queueMutex_);
            taskCV_.wait(lock, [this]() { return stop_ || !taskQueue_.empty(); });

            if (stop_ && taskQueue_.empty())
                return;

            task = std::move(taskQueue_.front());
            taskQueue_.pop();
        }

        task();

        {
            std::unique_lock<std::mutex> lock(queueMutex_);
            --activeTasks_;
        }
        doneCV_.notify_all();
    }
}
