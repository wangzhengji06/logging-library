#include <file_sink.hpp>
#include <formatter.hpp>
#include <logger.hpp>
#include <sink.hpp>

#include <chrono>
#include <iostream>
#include <memory>

// Writes for people to the console, and for programs to a file.
int main() {
    Logger logger{
        {std::make_shared<StreamSink>(
             std::cout, std::make_unique<TextFormatter>(std::chrono::locate_zone("Asia/Tokyo"))),
         std::make_shared<FileSink>("demo.jsonl", std::make_unique<JsonFormatter>())}};

    logger.info("program started");
    logger.log(Level::warning, "no price for \"Toyota\"");
    logger.error("line one\nline two");
}
