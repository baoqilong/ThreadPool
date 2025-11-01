#include "include/ThreadPool.h"

/**
 * Constructor: start the requested number of worker threads.
 */
ThreadPool::ThreadPool(size_t numThreads) : stop(false) {
    for (size_t i = 0; i < numThreads; ++i) {
        workers.emplace_back(&ThreadPool::workerThread, this);
    }
}

/**
 * Destructor: signal all workers to stop and join them.
 * The stop flag is set while holding the queue mutex, then all workers are notified.
 */
ThreadPool::~ThreadPool() {
    {
        std::unique_lock<std::mutex> lock(queueMutex);
        stop = true;
    }
    condition.notify_all();
    for (std::thread &worker : workers) {
        worker.join();
    }
}

/**
 * Worker thread main loop: wait for tasks, pop one and execute it.
 * The condition variable is used to sleep until there is work or the pool is stopping.
 */
void ThreadPool::workerThread() {
    while (true) {
        std::function<void()> task;
        {
            std::unique_lock<std::mutex> lock(queueMutex);
            condition.wait(lock, [this] { return stop || !tasks.empty(); });
            if (stop && tasks.empty()) {
                return;
            }
            task = std::move(tasks.front());
            tasks.pop();
        }
        // Execute the task outside the lock to avoid blocking other operations
        task();
    }
}