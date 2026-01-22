#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <string>

/**
 * @brief Message importance level.
 *
 * Messages with a level below the specified threshold
 * will not be logged.
 */
enum class LogLevel
{
    Debug = 0,
    Info = 1,
    Error = 2
};

/**
 * @brief Logging messages class.
 *
 * Uses a text file as a log.
 * Support filtering messages by importance level.
 */
class Logger
{
public:
    /**
     * @brief Logger constructor
     *
     * @param fileName - name of a journal file
     * @param level - message importance threshold
     *
     * @throws std::runtime_error if couldn't open a file
     */
    Logger(const std::string &fileName, LogLevel level);

    /**
     * @brief Destructor
     *
     * Correctly closes a journal  file.
     */
    ~Logger();

    /**
     * @brief Logging a message
     *
     * The message will be recorded only if
     * its level is not lower than the current logging level.
     *
     * @param level - message importance level
     * @param message - message text
     */
    void log(LogLevel level, const std::string &message);

    /**
     * @brief Changing the messages importance threshold
     *
     * @param level - new messages importance threshold
     */
    void setLogLevel(LogLevel level);

private:
    std::string m_fileName;
    LogLevel m_currentLevel;

    // Journal file
    std::ofstream *m_stream;

    /**
     * @brief Converting the importance level to a string
     */
    static std::string levelToString(LogLevel level);

    /**
     * @brief Getting the current time in text format
     */
    static std::string currentTime();
};

#endif // LOGGER_HPP
