#pragma once
#include <iostream>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <vector>
#include <queue>
#include <functional>
#include <future>

/**
 * @file ThreadPool.h
 * @brief Simple, thread-safe thread pool implementation (C++17).
 *
 * Features:
 * - Fixed number of worker threads created at construction time
 * - Supports submitting arbitrary callables via `enqueue`, returning a std::future for the result
 * - Gracefully stops and joins worker threads on destruction
 *
 * Example:
 * @code{.cpp}
 * ThreadPool pool(4);
 * auto fut = pool.enqueue([](int a,int b){ return a+b; }, 1, 2);
 * int s = fut.get(); // 3
 * @endcode
 *
 * Thread-safety and exceptions:
 * - `enqueue` is protected by an internal mutex and is safe to call concurrently from multiple threads.
 * - If the pool has been stopped (e.g. during destruction), `enqueue` throws std::runtime_error.
 * - Tasks are wrapped with std::packaged_task; exceptions thrown inside tasks propagate to the returned std::future.
 */

class ThreadPool {
public:
    /**
     * Construct a thread pool and start the requested number of worker threads.
     * @param numThreads Number of worker threads to create (recommended >= 1).
     */
    ThreadPool(size_t numThreads);

    /**
     * Destructor: notify all threads to stop and wait for them to finish.
     * The destructor sets an internal stop flag, notifies all workers, and then joins them.
     */
    ~ThreadPool();

    /**
     * Submit a task to the thread pool.
     * The template accepts any callable and its arguments. Returns a future for the result.
     *
     * Contract:
     * - On success: the task is enqueued and one worker is notified; a std::future<R> is returned.
     * - On failure: if the pool has been stopped, std::runtime_error is thrown immediately.
     *
     * @tparam F Callable type
     * @tparam Args Argument types
     * @param f Callable object (function, lambda, functor, etc.)
     * @param args Arguments forwarded to the callable
     * @return std::future<R> where R is the result type of f(args...)
     */
    template<class F, class... Args>
    auto enqueue(F&& f, Args&&... args)
    ->std::future<std::invoke_result_t<F, Args...>>{
        using R = std::invoke_result_t<F,Args...>;
        // Use std::packaged_task to get a std::future for the result
        auto task = std::make_shared<std::packaged_task<R()>>(
            std::bind(std::forward<F>(f),std::forward<Args>(args)...)
        );
        std::future<R> res = task->get_future();
        {
            // Protect modifications to the task queue with a mutex
            std::unique_lock<std::mutex> lock(queueMutex);
            if(stop) throw std::runtime_error("enqueue on stopped ThreadPool");
            tasks.emplace([task]() {(*task)();});
        }
        // Notify one waiting worker thread
        condition.notify_one();
        return res;
    }

private:
    // Worker threads
    std::vector<std::thread> workers;
    // Task queue: stores void() callables
    std::queue<std::function<void()>> tasks;
    // Mutex to protect the task queue
    std::mutex queueMutex;
    // Condition variable to notify workers
    std::condition_variable condition;
    // Stop flag: when true, no new tasks should be accepted and workers should exit
    bool stop;

    // Worker thread entry point
    void workerThread();
};