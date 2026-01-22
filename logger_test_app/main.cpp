#include "logger.hpp"

#include <iostream>
#include <string>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <sstream>

/**
 * The structure of the message passed to the workflow.
 */
struct LogMessage
{
    LogLevel level;
    std::string text;
};

/**
 * Thread-safe message queue.
 */
class MessageQueue
{
public:
    void push(const LogMessage &msg)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_queue.push(msg);
        m_cv.notify_one();
    }

    bool pop(LogMessage &msg)
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_cv.wait(lock, [&]
                  { return !m_queue.empty() || m_finished; });

        if (m_queue.empty())
            return false;

        msg = m_queue.front();
        m_queue.pop();
        return true;
    }

    void finish()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_finished = true;
        m_cv.notify_all();
    }

private:
    std::queue<LogMessage> m_queue;
    std::mutex m_mutex;
    std::condition_variable m_cv;
    bool m_finished = false;
};

/**
 * Converting a string to LogLevel.
 */
bool parseLogLevel(const std::string &str, LogLevel &level)
{
    if (str == "DEBUG")
    {
        level = LogLevel::Debug;
        return true;
    }
    if (str == "INFO")
    {
        level = LogLevel::Info;
        return true;
    }
    if (str == "ERROR")
    {
        level = LogLevel::Error;
        return true;
    }
    return false;
}

/**
 * Workflow: writes messages to the log.
 */
void loggerThread(Logger &logger, MessageQueue &queue)
{
    LogMessage msg;
    while (queue.pop(msg))
    {
        logger.log(msg.level, msg.text);
    }
}

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        std::cerr << "Usage: " << argv[0] << " <log_file> <default_level>\n";
        return 1;
    }

    std::string logFile = argv[1];
    LogLevel defaultLevel;

    if (!parseLogLevel(argv[2], defaultLevel))
    {
        std::cerr << "Invalid log level. Use DEBUG | INFO | ERROR\n";
        return 1;
    }

    Logger logger(logFile, defaultLevel);
    MessageQueue queue;

    std::thread worker(loggerThread, std::ref(logger), std::ref(queue));

    std::cout << "Enter message (type 'exit' to quit):\n";

    std::string line;
    while (true)
    {
        std::getline(std::cin, line);
        if (!std::cin || line == "exit")
            break;

        std::istringstream iss(line);
        std::string firstWord;
        iss >> firstWord;

        LogMessage msg;

        // Checking if the level is specified
        if (parseLogLevel(firstWord, msg.level))
        {
            std::getline(iss, msg.text);
            if (!msg.text.empty() && msg.text[0] == ' ')
                msg.text.erase(0, 1);
        }
        else
        {
            msg.level = defaultLevel;
            msg.text = line;
        }

        queue.push(msg);
    }

    queue.finish();
    worker.join();

    return 0;
}
