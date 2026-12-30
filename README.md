# Homework 14: The Logging Library

This is the code from lesson 13 and the start of your new repository. The thread pool is not in here yet: you do not
need it for this homework.

```text
include/log_msg.hpp      Level and LogMsg, as in the lesson
include/formatter.hpp    TODO, Part 1: TextFormatter and JsonFormatter
include/sink.hpp         Finished: Sink has a flush now, StreamSink has a formatter
include/file_sink.hpp    TODO, Part 2: FileSink
include/logger.hpp       TODO, Part 3: errors and flush
apps/demo.cpp            Writes to the console and to a file
test/                    Tests for everything
```

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```
