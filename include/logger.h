#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>

enum class LogLevel 
{
    low,
    mid,
    high
};

class Logger {
public:
    Logger (const std::string& filename, LogLevel defaultLevel)

    ~Logger();

    void setDefaultLevel(LogLevel level);

    void log(const std::string& message, LogLevel level);

private:
    std::ofstream fileStream;
    LogLevel defaultLevel;

    std::string getCurrentTime();
    std::string levelToString(LogLevel level);
};

#endif // LOGGER_H