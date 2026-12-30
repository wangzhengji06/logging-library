#include <formatter.hpp>

#include <gtest/gtest.h>

#include <chrono>
#include <format>
#include <source_location>
#include <string>
#include <string_view>
#include <utility>

namespace {

const std::source_location here{std::source_location::current()};

LogMsg message(std::string text) {
    using namespace std::chrono;
    return LogMsg{Level::warning, sys_days{2026y / December / 29} + 21h + 15min + 30s + 42ms, here,
                  std::move(text)};
}

std::string json(std::string_view escaped_text) {
    return std::format(R"({{"time":"2026-12-29T21:15:30.042Z","level":"warning",)"
                       R"("file":"formatter_test.cpp","line":{},"text":"{}"}})",
                       here.line(), escaped_text);
}

} // namespace

TEST(TextFormatter, UsesUtcByDefault) {
    EXPECT_EQ(TextFormatter{}.format(message("3 prices are missing")),
              std::format("2026-12-29 21:15:30.042+00:00 [warning] formatter_test.cpp:{}: "
                          "3 prices are missing",
                          here.line()));
}

TEST(TextFormatter, CanUseAnotherTimeZone) {
    const TextFormatter formatter{std::chrono::locate_zone("Asia/Tokyo")};
    EXPECT_TRUE(
        formatter.format(message("hello")).starts_with("2026-12-30 06:15:30.042+09:00 [warning] "));
}

TEST(TextFormatter, KnowsSummerTime) {
    using namespace std::chrono;
    const TextFormatter formatter{locate_zone("Europe/Berlin")};
    LogMsg msg{message("hello")};
    EXPECT_TRUE(formatter.format(msg).starts_with("2026-12-29 22:15:30.042+01:00 "));
    msg.time = sys_days{2026y / July / 1} + 12h;
    EXPECT_TRUE(formatter.format(msg).starts_with("2026-07-01 14:00:00.000+02:00 "));
}

TEST(JsonFormatter, WritesOneObject) {
    EXPECT_EQ(JsonFormatter{}.format(message("3 prices are missing")),
              json("3 prices are missing"));
}

TEST(JsonFormatter, EscapesQuotesAndBackslashes) {
    EXPECT_EQ(JsonFormatter{}.format(message(R"(no file "C:\prices")")),
              json(R"(no file \"C:\\prices\")"));
}

TEST(JsonFormatter, EscapesControlCharacters) {
    EXPECT_EQ(JsonFormatter{}.format(message("a\nb\tc\x01"
                                             "d")),
              json(R"(a\nb\tc\u0001d)"));
}

TEST(JsonFormatter, LeavesJapaneseTextAsItIs) {
    EXPECT_EQ(JsonFormatter{}.format(message("東京")), json("東京"));
}
