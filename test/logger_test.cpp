#include "collecting_sink.hpp"

#include <logger.hpp>

#include <gtest/gtest.h>

#include <chrono>
#include <memory>
#include <source_location>
#include <stdexcept>
#include <thread>
#include <vector>

TEST(Logger, FillsInLevelTimeAndText) {
    const std::shared_ptr<CollectingSink> sink{std::make_shared<CollectingSink>()};
    Logger logger{{sink}};
    const std::chrono::system_clock::time_point before{std::chrono::system_clock::now()};
    logger.log(Level::warning, "careful");
    const std::chrono::system_clock::time_point after{std::chrono::system_clock::now()};

    ASSERT_EQ(sink->messages.size(), 1U);
    EXPECT_EQ(sink->messages[0].level, Level::warning);
    EXPECT_EQ(sink->messages[0].text, "careful");
    EXPECT_GE(sink->messages[0].time, before);
    EXPECT_LE(sink->messages[0].time, after);
}

TEST(Logger, KnowsTheLineOfTheCaller) {
    const std::shared_ptr<CollectingSink> sink{std::make_shared<CollectingSink>()};
    Logger logger{{sink}};
    // All on neighbouring lines, so that we can count.
    const std::source_location here{std::source_location::current()};
    logger.log(Level::info, "one line later");
    logger.info("two lines later");
    logger.error("three lines later");

    ASSERT_EQ(sink->messages.size(), 3U);
    for (unsigned i{0}; i < 3; ++i) {
        EXPECT_EQ(sink->messages[i].where.line(), here.line() + i + 1);
        EXPECT_STREQ(sink->messages[i].where.file_name(), here.file_name());
    }
}

TEST(Logger, DropsMessagesBelowTheMinimum) {
    const std::shared_ptr<CollectingSink> sink{std::make_shared<CollectingSink>()};
    Logger logger{{sink}, Level::warning};
    logger.log(Level::debug, "no");
    logger.info("no");
    logger.log(Level::warning, "yes");
    logger.error("yes");
    EXPECT_EQ(sink->messages.size(), 2U);
}

TEST(Logger, WritesToAllSinks) {
    const std::shared_ptr<CollectingSink> first{std::make_shared<CollectingSink>()};
    const std::shared_ptr<CollectingSink> second{std::make_shared<CollectingSink>()};
    Logger logger{{first, second}};
    logger.info("hello");
    EXPECT_EQ(first->messages.size(), 1U);
    EXPECT_EQ(second->messages.size(), 1U);
}

// Like a target that is gone.
class BrokenSink : public Sink {
  public:
    void write(const LogMsg &) override { throw std::runtime_error{"no connection"}; }

    void flush() override { throw std::runtime_error{"no connection"}; }
};

class FlushCountingSink : public CollectingSink {
  public:
    void flush() override { ++flushes; }

    int flushes{0};
};

TEST(Logger, ABrokenSinkDoesNotDisturbTheOthers) {
    const std::shared_ptr<CollectingSink> second{std::make_shared<CollectingSink>()};
    Logger logger{{std::make_shared<BrokenSink>(), second}};
    EXPECT_EQ(logger.error_count(), 0U);
    EXPECT_NO_THROW(logger.info("one"));
    EXPECT_NO_THROW(logger.info("two"));
    EXPECT_EQ(second->messages.size(), 2U);
    EXPECT_EQ(logger.error_count(), 2U);
}

TEST(Logger, FlushReachesAllSinks) {
    const std::shared_ptr<FlushCountingSink> second{std::make_shared<FlushCountingSink>()};
    Logger logger{{std::make_shared<BrokenSink>(), second}};
    EXPECT_NO_THROW(logger.flush());
    EXPECT_EQ(second->flushes, 1);
    EXPECT_EQ(logger.error_count(), 1U);
}

TEST(Logger, CountsErrorsFromManyThreads) {
    Logger logger{{std::make_shared<BrokenSink>()}};
    {
        std::vector<std::jthread> threads{};
        for (int i{0}; i < 4; ++i) {
            threads.emplace_back([&logger] {
                for (int n{0}; n < 5000; ++n) {
                    logger.info("lost");
                }
            });
        }
    }
    EXPECT_EQ(logger.error_count(), 20'000U);
}
