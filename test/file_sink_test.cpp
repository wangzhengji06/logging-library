#include <file_sink.hpp>
#include <formatter.hpp>

#include <gtest/gtest.h>

#include <cstddef>
#include <filesystem>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>
#include <vector>

namespace {

LogMsg message(Level level, std::string text) {
    LogMsg msg{};
    msg.level = level;
    msg.text = std::move(text);
    return msg;
}

std::vector<std::string> lines_of(const std::filesystem::path &path) {
    std::ifstream file{path};
    std::vector<std::string> lines{};
    std::string line{};
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    return lines;
}

// Every test gets its own file, which does not exist yet.
class FileSinkTest : public testing::Test {
  protected:
    FileSinkTest()
        : path{std::filesystem::path{testing::TempDir()} /
               (std::string{"file_sink_"} +
                testing::UnitTest::GetInstance()->current_test_info()->name() + ".log")} {
        std::filesystem::remove(path);
    }

    ~FileSinkTest() override { std::filesystem::remove(path); }

    std::filesystem::path path;
};

} // namespace

TEST_F(FileSinkTest, WritesOneLinePerMessage) {
    const LogMsg msg{message(Level::info, "hello")};
    {
        FileSink sink{path, std::make_unique<JsonFormatter>()};
        sink.write(msg);
        sink.write(msg);
    }
    const std::string line{JsonFormatter{}.format(msg)};
    EXPECT_EQ(lines_of(path), (std::vector<std::string>{line, line}));
}

TEST_F(FileSinkTest, KeepsTheOldLines) {
    for (int run{0}; run < 3; ++run) {
        FileSink sink{path};
        sink.write(message(Level::info, "started"));
    }
    EXPECT_EQ(lines_of(path).size(), 3U);
}

TEST_F(FileSinkTest, ThrowsIfTheFileCannotBeOpened) {
    EXPECT_THROW(FileSink{path / "no" / "such" / "folder"}, std::runtime_error);
}

TEST_F(FileSinkTest, AnErrorIsInTheFileAtOnce) {
    FileSink sink{path};
    sink.write(message(Level::info, "before"));
    sink.write(message(Level::error, "bad"));
    // The sink still exists: nobody has closed the file.
    EXPECT_EQ(lines_of(path).size(), 2U);
}

TEST_F(FileSinkTest, FlushWritesEverything) {
    FileSink sink{path};
    sink.write(message(Level::info, "one"));
    sink.write(message(Level::info, "two"));
    sink.flush();
    EXPECT_EQ(lines_of(path).size(), 2U);
}

// Linux has a special file that behaves like a full disk.
TEST(FileSink, ThrowsEveryTimeIfTheDiskIsFull) {
    FileSink sink{"/dev/full"};
    EXPECT_THROW(sink.write(message(Level::error, "1")), std::runtime_error);
    EXPECT_THROW(sink.write(message(Level::error, "2")), std::runtime_error);
    EXPECT_NO_THROW(sink.write(message(Level::info, "only in memory")));
    EXPECT_THROW(sink.flush(), std::runtime_error);
}

TEST_F(FileSinkTest, KeepsLinesWholeWithFourThreads) {
    const LogMsg msg{message(Level::info, "a text that must stay in one piece")};
    {
        FileSink sink{path};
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
    const std::vector<std::string> lines{lines_of(path)};
    EXPECT_EQ(lines.size(), 8000U);
    for (const std::string &line : lines) {
        ASSERT_EQ(line, expected);
    }
}
