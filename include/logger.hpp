#pragma once

#include <log_msg.hpp>
#include <sink.hpp>

#include <chrono>
#include <cstddef>
#include <memory>
#include <source_location>
#include <string>
#include <utility>
#include <vector>

// Gives every message to all of its sinks. Drops messages below min_level.
//
// Logging must not stop the program: if a sink throws, the logger counts the
// error, and the other sinks still get the message.
class Logger {
public:
  explicit Logger(
    std::vector<std::shared_ptr<Sink>> sinks,
    Level                              min_level = Level::info)
    : m_sinks{std::move(sinks)}, m_min_level{min_level}
  {
  }

  [[nodiscard]] bool is_enabled(Level level) const
  {
    return level >= m_min_level;
  }

  void log(
    Level                level,
    std::string          text,
    std::source_location where = std::source_location::current())
  {
    if (!is_enabled(level)) {
      return;
    }
    const LogMsg msg{
      level, std::chrono::system_clock::now(), where, std::move(text)};
    for (const std::shared_ptr<Sink>& sink : m_sinks) {
      sink->write(msg); // TODO: what if it throws?
    }
  }

  // Everything logged so far reaches the targets.
  void flush()
  {
    // TODO
  }

  // How often a sink has thrown.
  [[nodiscard]] std::size_t error_count() const
  {
    return 0; // TODO
  }

  void info(
    std::string          text,
    std::source_location where = std::source_location::current())
  {
    log(Level::info, std::move(text), where);
  }

  void error(
    std::string          text,
    std::source_location where = std::source_location::current())
  {
    log(Level::error, std::move(text), where);
  }

private:
  // Pointers, because Sink is abstract. shared_ptr, because several loggers may
  // own the same sink, for example for one file: it lives until the last owner
  // is gone. This does not make write thread-safe; that is the sink's own job.
  std::vector<std::shared_ptr<Sink>> m_sinks;
  Level                              m_min_level;
};
