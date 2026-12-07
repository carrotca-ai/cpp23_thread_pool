#include "thread_pool.hpp"
#include <iostream>
#include <vector>
#include <future>
#include <exception>
#include <cstddef>

int main()
{
    try
    {
        tp::ThreadPool pool{8};
        std::vector<std::future<int>> results;

        std::cout << "Spawning tasks...\n";

        for (int i{}; i <= 100; ++i)
        {
            results.push_back(pool.submit([i](){return i * 2;}));
        }

        for (std::size_t i{}; i < results.size(); ++i)
        {
            std::cout << "Task #" << i + 1 << ": " << results[i].get() << '\n';
        }
        std::cout << "All tasks are done!\n";
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    return 0;
}