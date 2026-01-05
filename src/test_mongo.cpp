#include <thread>
#include <iostream>
#include <boost/asio/io_context.hpp>

#include "test_mongo.h"

int main() {
    boost::asio::io_context io_context;
    constexpr int thread_count = 4; // Use a reasonable number of threads

    std::vector<std::thread> workers;
    workers.reserve(thread_count);

    for (int i = 0; i < thread_count; ++i) {
        workers.emplace_back([&io_context] {
            io_context.run();
        });
    }
}
