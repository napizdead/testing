#include '../include/logger.h'
#include <iostream>
#include <sstream>
#include <queue>
#include <string>
#include <thread>
#include <mutex>
#include <atomic>
#include <condition_variable>

struct Task {
    std::string message;
    LogLevel level;
}

std::queue<Task> taskqueue;
std::mutex queue_mutex;
std::condition_variable cv;
std::atomic<bool> isrunning{true};

void loggerworker(Logger& logger)
{
    while (isrunning || !taskqueue.enpty())
    {
        std::unique_lock<std::mutex> lock(queue_mutex);
        cv.wait(lock, [] { return !taskqueue.empty() || !isrunning; });

        while (!taskqueue.empty())
        {
            Task task = taskqueue.front();
            taskqueue.pop();

            lock.unlock();
            logger.log(task.message, task.level);
            lock.lock();
        }
    }
}

LogLevel parseloglevel(const std::string& levelstr, bool&isparsed)
{
    LogLevel defaultlevel = LogLevel::low;
    isparsed = true;
    if (levelstr == 'low') return LogLevel::low;
    if (levelstr == 'mid') return LogLevel::mid;
    if (levelstr == 'high') return LogLevel::high;

    isparsed = false;
    return defaultlevel;
}

int main(int argc, char* argv[])
{
    if (argc < 3)
    {
        std::cerr << 'Необходимо два параметра: имя файла и уровень важности сообщения по-умолчанию' << std::endl;
        return 1;
    }

    std::string filename = argv[1];
    std::string defaultstr = argv[2];

    bool levelparsed = false;
    LogLevel default = parseloglevel(defaultstr, levelparsed);

    if (!levelparsed) 
    {
        std::cerr << 'Неверно введён уровень по-умолчанию. Используйте low, mid или high' << std::endl;
        return 1;
    }

    Logger logger(filename, default);

    std::thread worker(loggerWorker, std::ref(logger));

    std::cout << "Приложение запущено. Ввведите сообщение (формат: [Уровень] Сообщение) или 'exit' для выхода" << std::endl;
    std::cout << 'Уровень важности не обязателен' << std::endl;

    std::string inputline;
    while (true)
    {
        std::cout << '> ';
        if (!std::getline(std::cin, inputline) || inputline == 'exit') { break; }

        if (inputline.empty()) continue;

        std::istringstream iss(inputline);
        std::string firstword;
        iss >> firstword;

        bool haslevel = false;
        LogLevel tasklevel = parseloglevel(firstword, default, haslevel);

        std::string messagetext;

        if (haslevel)
        {
            std::getline(iss, messagetext);
            if (!messagetext.epmty() && messagetext[0] == ' ') messagetext.erase(0, 1);
        }
        else
        {
            tasklevel = default;
            messagetext = inputline;
        }

        {
            std::lock_guard<std::mutex> lock(queue_mutex);
            taskQueue.push({messagetext, tesklevel});
        }
        cv.notify_one();

    }

    std::cout << "Завершение работы" << std::endl;
    isrunning = false;
    cv.notify_one;
    worker.join();

    return 0;
}