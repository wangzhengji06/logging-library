#pragma once

#include <log_msg.hpp>
#include <string_view>

#include <chrono>
#include <filesystem>
#include <format>
#include <string>

namespace detail {
[[nodiscard]] inline std::string file_name_of(const LogMsg &msg) {
    const std::filesystem::path file_path{msg.where.file_name()};
    return file_path.filename().string();
}

[[nodiscard]] inline auto time_in_ms(const LogMsg &msg) {
    return std::chrono::floor<std::chrono::milliseconds>(msg.time);
}

[[nodiscard]] inline std::string json_escape(std::string_view text) {
    std::string result;
    result.reserve(text.size());

    for (unsigned char c : text) {
        switch (c) {
        case '"':
            result += R"(\")";
            break;
        case '\\':
            result += R"(\\)";
            break;
        case '\n':
            result += R"(\n)";
            break;
        case '\t':
            result += R"(\t)";
            break;
        default:
            if (c < 32) {
                result += std::format("\\u{:04x}", c);
            } else {
                result += static_cast<char>(c);
            }
        }
    }

    return result;
}
} // namespace detail

// Makes the text of one log entry, without a line break at the end.
// Several threads may call format at the same time.
class Formatter {
  public:
    virtual ~Formatter() = default;

    [[nodiscard]] virtual std::string format(const LogMsg &msg) const = 0;
};

// For people:
// 2026-12-30 06:15:30.042+09:00 [warning] main.cpp:12: 3 prices are missing
class TextFormatter : public Formatter {
  public:
    explicit TextFormatter(const std::chrono::time_zone *zone = std::chrono::locate_zone("UTC"))
        : m_zone{zone} {}

    [[nodiscard]] std::string format(const LogMsg &msg) const override {
        const auto rounded_time = detail::time_in_ms(msg);
        const std::chrono::zoned_time local_zt{m_zone, rounded_time};
        const std::string file_name{detail::file_name_of(msg)};
        return std::format("{:%F %T%Ez} [{}] {}:{}: {}", local_zt, to_string(msg.level), file_name,
                           msg.where.line(), msg.text);
    }

  private:
    // A plain pointer: the time zones belong to the standard library and are
    // never destroyed.
    const std::chrono::time_zone *m_zone;
};

// For programs: one JSON object per message, in one line, always in UTC:
// {"time":"2026-12-29T21:15:30.042Z","level":"warning","file":"main.cpp",
//  "line":12,"text":"3 prices are missing"}
// (Two lines only here in the comment. No spaces between the parts.)
class JsonFormatter : public Formatter {
  public:
    [[nodiscard]] std::string format(const LogMsg &msg) const override {
        // TODO
        const auto time = detail::time_in_ms(msg);
        return std::format("{{\"time\":\"{:%FT%T}Z\",\"level\":\"{}\",\"file\":\"{}\",\"line\":{},"
                           "\"text\":\"{}\"}}",
                           time, to_string(msg.level),
                           detail::json_escape(detail::file_name_of(msg)), msg.where.line(),
                           detail::json_escape(msg.text));
    }
};
