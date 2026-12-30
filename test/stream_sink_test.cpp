#include <formatter.hpp>
#include <sink.hpp>

#include <gtest/gtest.h>

#include <cstddef>
#include <memory>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

TEST(StreamSink, UsesItsFormatter) {
    std::ostringstream stream{};
    StreamSink sink{stream, std::make_unique<JsonFormatter>()};
    LogMsg msg{};
    msg.text = "hello";
    sink.write(msg);
    sink.write(msg);
    const std::string line{JsonFormatter{}.format(msg) + '\n'};
    EXPECT_EQ(stream.str(), line + line);
}

TEST(StreamSink, KeepsLinesWholeWithFourThreads) {
    std::ostringstream stream{};
    StreamSink sink{stream};
    LogMsg msg{};
    msg.text = "a text that must stay in one piece";
    {
        std::vector<std::jthread> threads{};
        for (int i{0}; i < 4; ++i) {
            threads.emplace_back([&sink, &msg] {
                for (int n{0}; n < 2000; ++n) {
                    sink.write(msg);
                }
            });
        }
    }
    const std::string expected{TextFormatter{}.format(msg)};
    std::istringstream lines{stream.str()};
    std::string line{};
    std::size_t whole{0};
    while (std::getline(lines, line)) {
        if (line == expected) {
            ++whole;
        }
    }
    EXPECT_EQ(whole, 8000U);
}
