#pragma once
#include <string>
#include <fstream>

using namespace std;

enum class LogLevel {
    DEBUG,
    INFO,
    ERROR
};

class Logger {
public:
    Logger(const string& filename, LogLevel defaultLevel);
    ~Logger();

    void logMessage(const string& message, LogLevel level);   // Логирование с явным уровнем


    void logMessage(const string& message);     // Логирование с уровнем по умолчанию


    void setDefaultLogLevel(LogLevel newLevel); // Изменение уровня по умолчанию

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

private:
    string m_filename;
    LogLevel m_defaultLevel;
    ofstream m_logFile;
};
