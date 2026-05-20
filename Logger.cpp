#include "Logger.hpp"
#include <mutex>

Logger::Logger(const std::string &filename)
{
    file.open(filename, std::ios::out);
}

Logger::~Logger()
{
    if (file.is_open())
    {
        file.close();
    }
}

void Logger::log(const std::string &message)
{
    std::lock_guard<std::mutex> lock(mutex);
    file << message << '\n';
}
