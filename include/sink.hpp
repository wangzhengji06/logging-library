#pragma once

#include <formatter.hpp>
#include <log_msg.hpp>

#include <memory>
#include <mutex>
#include <ostream>
#include <string>
#include <utility>

// A place where log messages go: the console, a file, the network, ...
// Several threads may call write and flush at the same time.
// Both may throw if the target does not work.
class Sink {
  public:
    virtual ~Sink() = default;

    virtual void write(const LogMsg &msg) = 0;

    // Makes sure that everything written so far has reached the target.
    // Sinks that keep nothing back do not need to change it.
    virtual void flush() {}
};

// Writes one line per message to any std::ostream: std::cout, or a
// std::ostringstream in a test. The stream must outlive the sink.
class StreamSink : public Sink {
  public:
    // unique_ptr: only this sink uses the formatter. It must not be null.
    explicit StreamSink(std::ostream &stream,
                        std::unique_ptr<Formatter> formatter = std::make_unique<TextFormatter>())
        : m_stream{stream}, m_formatter{std::move(formatter)} {}

    void write(const LogMsg &msg) override {
        // Outside the lock: every thread can format its own line.
        const std::string line{m_formatter->format(msg) + '\n'};
        std::scoped_lock<std::mutex> lock{m_mutex};
        m_stream << line;
    }

    void flush() override {
        std::scoped_lock<std::mutex> lock{m_mutex};
        m_stream.flush();
    }

  private:
    std::ostream &m_stream;
    std::unique_ptr<Formatter> m_formatter;
    std::mutex m_mutex{}; // protects m_stream
};
