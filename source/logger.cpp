#include "logger.h"
#include <iostream>
#include <iomanip>
#include <ctime>
#include<chrono>

using namespace std;

Logger::Logger(const string& filename, LogLevel defaultLevel)
    : m_filename(filename), m_defaultLevel(defaultLevel)
{
    m_logFile.open(m_filename, ios::app);
    if (!m_logFile.is_open()) {
        cerr << "Ошибка открытия файла журнала: " << m_filename << endl;
    }
}

Logger::~Logger() {
    if (m_logFile.is_open()) {
        m_logFile.close();
    }
}

void Logger::logMessage(const string& message, LogLevel level) {
    if (static_cast<int>(level) < static_cast<int>(m_defaultLevel)) {
        return; // фильтрация по уровню
    }

    // Время
    auto now = chrono::system_clock::now();
    time_t now_time = chrono::system_clock::to_time_t(now);
    tm local_tm{};
#ifdef _WIN32
    localtime_s(&local_tm, &now_time);
#else
    localtime_r(&now_time, &local_tm);
#endif
    m_logFile << "[" << put_time(&local_tm, "%Y-%m-%d %H:%M:%S") << "] ";    //Формируем формат запси

    switch (level) {
    case LogLevel::DEBUG: m_logFile << "[DEBUG] "; break;
    case LogLevel::INFO:  m_logFile << "[INFO] "; break;
    case LogLevel::ERROR: m_logFile << "[ERROR] "; break;
    }

    m_logFile << message << endl;
    m_logFile.flush();
}

void Logger::logMessage(const string& message) {
    logMessage(message, m_defaultLevel);
}

void Logger::setDefaultLogLevel(LogLevel newLevel) {
    m_defaultLevel = newLevel;
}
