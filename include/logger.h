#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <mutex>

// Перечисление уровней важности сообщения
enum class LogLevel 
{
    low,
    mid,
    high
};

class Logger {
public:
    // Библиотека при инициализации должна принимать имя файла журнала и уровень важности по умолчанию.
    Logger(const std::string& filename, LogLevel defaultLevel);

    // Деструктор файла
    ~Logger();

    // Требуемая возможность менять уровень важности сообщений по умолчанию после инициализации
    void setdefault(LogLevel level);

    // Метод для записи сообщений в журнал
    void log(const std::string& message, LogLevel level);

private:
    std::ofstream fileStream;
    LogLevel defaultLevel;
    
    // Вспомогательные приватные методы
    std::string getTime();
    std::string levelToStr(LogLevel level);

    std::mutex logMutex; // Мьютекс для защиты файла от других потоков
};

#endif // LOGGER_H