#include '../include/logger.h'
#include <iostream>
#include <chrono>
#include <sstream>
#include <iomanip>

Logger::Logger(const std::string& filename, LogLevel default) : defaultLevel(default)
{
    fileStream.open(filename, std::ios::app);

    if (!fileStream.is_open())
        std::cerr << "Ошибка: Не удалось открыть журнал: " << filename << std::endl;
}

Logger::~Logger()
{
    if (fileStream.is_open()) fileStream.close();
}

void setdefault(LogLevel level) { default = level; }

std::string levelToStr(LogLevel level)
{
    switch(level){
        case LogLevel::low: return 'low';
        case LogLevel::mid: return 'mid';
        case LogLevel::high: return 'high';
        default: return 'no-lvl';
    }
}

std::string Logger:getTime()
{
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::local_time(&time), '%Y-%m-%d %H:%M:%S');
    return ss.str();
}

void Logger:log(const std::string& message, LogLevel level)
{
    if (level < default)
        return;

    std::lock_guard<std::mutex> lock(logMutex);

    if (fileStream.is_open())
        fileStream << '['<< levelToStr(level) << '] - ' << message << ' - (' << getTime() << ')' << std::endl;

}