#pragma once

#include <sink.hpp>

#include <vector>

// Keeps all messages, so that a test can look at them.
class CollectingSink : public Sink {
public:
  void write(const LogMsg& msg) override
  {
    messages.push_back(msg);
  }

  std::vector<LogMsg> messages{};
};
