#include "logger.hpp"

#include <fstream>
#include <stdexcept>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

/**
 * Logger constructor.
 * Opens the log file in append mode.
 */
Logger::Logger(const std::string &fileName, LogLevel level)
    : m_fileName(fileName),
      m_currentLevel(level),
      m_stream(nullptr)
{
    m_stream = new std::ofstream(m_fileName, std::ios::app);
    if (!m_stream->is_open())
    {
        delete m_stream;
        m_stream = nullptr;
        throw std::runtime_error("failed to open log file: " + m_fileName);
    }
}

/**
 * Destructor.
 * Closes the log file.
 */
Logger::~Logger()
{
    if (m_stream)
    {
        m_stream->close();
        delete m_stream;
    }
}

/**
 * Writing a message to the log.
 */
void Logger::log(LogLevel level, const std::string &message)
{
    // Filtering by importance level
    if (level < m_currentLevel)
        return;

    if (!m_stream || !m_stream->is_open())
        throw std::runtime_error("Log file is not open");

    (*m_stream)
        << "[" << currentTime() << "]"
        << "[" << levelToString(level) << "]"
        << message << std::endl;

    // Forced writing to a file
    m_stream->flush();
}

/**
 * Changing the messages importance threshold.
 */
void Logger::setLogLevel(LogLevel level)
{
    m_currentLevel = level;
}

/**
 * Converting the importance level to a string.
 */
std::string Logger::levelToString(LogLevel level)
{
    switch (level)
    {
    case LogLevel::Debug:
        return "DEBUG";
    case LogLevel::Info:
        return "INFO";
    case LogLevel::Error:
        return "ERROR";
    default:
        return "UNKNOWN";
    }
}

/**
 * Getting the current system time in the format:
 * YYYY-MM-DD HH:MM:SS
 */
std::string Logger::currentTime()
{
    auto now = std::chrono::system_clock::now();
    std::time_t time = std::chrono::system_clock::to_time_t(now);

    std::tm tm{};
    localtime_r(&time, &tm);

    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}
