#pragma once

#include <log_msg.hpp>

#include <chrono>
#include <string>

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
        // TODO
        (void)msg;
        return {};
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
        (void)msg;
        return {};
    }
};
