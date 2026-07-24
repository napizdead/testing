#include "../include/logger.h"
#include <iostream>
#include <sstream>
#include <queue>
#include <string>
#include <thread>
#include <mutex>
#include <atomic>
#include <condition_variable>

// Структура для передачи данных между потоками
struct Task {
    std::string message;
    LogLevel level;
};

// Примитивы синхронизации 
std::queue<Task> taskqueue;
std::mutex queuemutex;
std::condition_variable cv;
std::atomic<bool> isrunning{true}; // Флаг для завершения программы

// Функция фонового потока, записывает в журнал
void loggerworker(Logger& logger)
{
    while (isrunning || !taskqueue.empty())
    {
        std::unique_lock<std::mutex> lock(queuemutex);

        // Поток ждёт, пока в очереди не появится таск (или сигнал завершения)
        cv.wait(lock, [] { return !taskqueue.empty() || !isrunning; });

        // Берём таски из нашей очереди
        while (!taskqueue.empty())
        {
            Task task = taskqueue.front();
            taskqueue.pop();

            // Разблокируем очередь, чтобы главный поток мог записывать задачи в очередь
            // Пока главный поток записывает задачи в очередь, этот поток пишет сообщения в файл
            lock.unlock();
            logger.log(task.message, task.level);
            lock.lock();
        }
    }
}

// Функция, которая парсит уровень важности сообщения из строки
LogLevel parseloglevel(const std::string& levelstr, bool&isparsed)
{
    LogLevel defaultlevel = LogLevel::low;
    isparsed = true;
    if (levelstr == "low") return LogLevel::low;
    if (levelstr == "mid") return LogLevel::mid;
    if (levelstr == "high") return LogLevel::high;

    isparsed = false;
    return defaultlevel;
}

int main(int argc, char* argv[])
{
    if (argc < 3)
    {
        std::cerr << "Необходимо два параметра: имя файла и уровень важности сообщения по-умолчанию" << std::endl;
        return 1;
    }

    std::string filename = argv[1];
    std::string defaultstr = argv[2];

    bool levelparsed = false;
    LogLevel defaultlevel = parseloglevel(defaultstr, levelparsed);

    if (!levelparsed) 
    {
        std::cerr << "Неверно введён уровень по-умолчанию. Используйте low, mid или high" << std::endl;
        return 1;
    }

    Logger logger(filename, defaultlevel);

    std::thread worker(loggerworker, std::ref(logger));

    std::cout << "Приложение запущено. Ввведите сообщение (формат: Уровень Сообщение) или 'exit' для выхода" << std::endl;
    std::cout << "Уровень важности не обязателен" << std::endl;

    std::string inputline;

    // После передачи данных сразу ожидание нового ввода от пользователя
    while (true)
    {
        std::cout << "> ";
        if (!std::getline(std::cin, inputline) || inputline == "exit") { break; }

        if (inputline.empty()) continue;

        std::istringstream iss(inputline);
        std::string firstword;
        iss >> firstword;

        bool haslevel = false;
        LogLevel tasklevel = parseloglevel(firstword, haslevel);

        std::string messagetext;

        if (haslevel)
        {
            std::getline(iss, messagetext);
            if (!messagetext.empty() && messagetext[0] == ' ') messagetext.erase(0, 1);
        }
        else
        {
            tasklevel = defaultlevel;
            messagetext = inputline;
        }

        // Создаём искусственную область видимости, чтобы мьютекс освободился автоматически,
        // передаём данные в очередь с использованием lock_guard, чтобы избежать зависания
        {
            std::lock_guard<std::mutex> lock(queuemutex);
            taskqueue.push({messagetext, tasklevel});
        }
        cv.notify_one(); // Будим фоновый поток

    }

    // Корректное завершение работы программы
    std::cout << "Завершение работы" << std::endl;
    isrunning = false;
    cv.notify_one();
    worker.join();

    return 0;
}