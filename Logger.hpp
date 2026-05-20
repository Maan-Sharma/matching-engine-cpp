#pragma once

#include <fstream>
#include <string>
#include <mutex>

class Logger
{
private:
    std::ofstream file;

    std::mutex mutex;

public:
    explicit Logger(const std::string &filename);

    ~Logger();

    void log(const std::string &message);
};
