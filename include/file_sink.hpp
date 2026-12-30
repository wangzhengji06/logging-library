#pragma once

#include <formatter.hpp>
#include <log_msg.hpp>
#include <sink.hpp>

#include <filesystem>
#include <memory>

// Adds one line per message to the end of a file.
//
// A message with Level::error is in the file when write returns. Other messages
// may be written later.
class FileSink : public Sink {
  public:
    // Throws std::runtime_error if the file cannot be opened.
    explicit FileSink(const std::filesystem::path &path,
                      std::unique_ptr<Formatter> formatter = std::make_unique<TextFormatter>()) {
        // TODO
        (void)path;
        (void)formatter;
    }

    // Throws std::runtime_error if the file does not take the data, for example
    // because the disk is full.
    void write(const LogMsg &msg) override {
        // TODO
        (void)msg;
    }

    // Throws like write.
    void flush() override {
        // TODO
    }
};
