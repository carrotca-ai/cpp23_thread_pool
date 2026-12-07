#pragma once

#include <thread>
#include <vector>
#include <queue>
#include <functional>
#include <mutex>
#include <condition_variable>
#include <future>
#include <utility>
#include <type_traits>
#include <stdexcept>
#include <cstddef>

namespace tp
{
    class ThreadPool
    {
        std::vector<std::thread> m_pool;
        std::queue<std::move_only_function<void()>> m_queue{};
        std::mutex m_mtx{};
        std::condition_variable m_cv{};
        bool m_isStopping{};
    public:
        explicit ThreadPool(int numThreads)
        {
            if (numThreads <= 0)
            {
                throw std::invalid_argument("Thread count must be positive");
            }
            m_pool.reserve(numThreads);
            while (numThreads != static_cast<int>(m_pool.size()))
            {
                m_pool.emplace_back(&ThreadPool::worker, this);
            }
        }
        ~ThreadPool()
        {
            std::unique_lock lock{ m_mtx };
            m_isStopping = true;
            lock.unlock();
            m_cv.notify_all();
            for (std::size_t i{}; i < m_pool.size(); ++i)
            {
                m_pool[i].join();
            }
        }
        template<typename T>
        auto submit(T&& func)
        {
            using R = std::invoke_result_t<std::decay_t<T>&>;

            std::packaged_task<R()> task{ std::forward<T>(func) };
            auto future{ task.get_future() };

            std::unique_lock lock{ m_mtx };
            m_queue.emplace(std::move(task));
            lock.unlock();
            m_cv.notify_one();

            return future;
        }


    private:
        void worker()
        {
            while (true)
            {
                std::unique_lock lock{ m_mtx };
                while (m_queue.empty() && !m_isStopping)
                {
                    m_cv.wait(lock);
                }
                if (!m_queue.empty())
                {
                    auto task{ std::move(m_queue.front()) }; m_queue.pop();
                    lock.unlock();
                    task();
                }
                else
                {
                    break;
                }
            }
        }
    };
}