#pragma once

#include <stdexcept>
#include <string>

namespace except {

class QueueExcept : public std::runtime_error {
public:
    explicit QueueExcept(const std::string& message)
        : std::runtime_error(message) {}
};

class EmptyQueueExcept: public QueueExcept{
public:
    explicit EmptyQueueExcept(const std::string& message)
        : QueueExcept(message) {}
};

} // namespace exept

