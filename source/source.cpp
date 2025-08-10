#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include "logger.h"

using namespace std;

queue<pair<string, LogLevel>> messageQueue;
mutex queueMutex;
condition_variable cv;
bool stopLogging = false;

void loggingThread(Logger& logger) {
    while (true) {
        unique_lock<mutex> lock(queueMutex);
        cv.wait(lock, [] { return !messageQueue.empty() || stopLogging; });

        if (stopLogging && messageQueue.empty()) {
            break;
        }

        auto [message, level] = messageQueue.front();
        messageQueue.pop();
        lock.unlock();

        logger.logMessage(message, level);
    }
}

LogLevel parseLogLevel(const string& str, bool& ok) {
    ok = true;
    if (str == "DEBUG") return LogLevel::DEBUG;
    if (str == "INFO")  return LogLevel::INFO;
    if (str == "ERROR") return LogLevel::ERROR;
    ok = false;
    return LogLevel::INFO;
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "ru");

    if (argc != 3) {
        cerr << "Использование: ./app <файл_журнала> <уровень_по_умолчанию>" << endl;
        return 1;
    }

    bool ok;
    LogLevel defaultLevel = parseLogLevel(argv[2], ok);
    if (!ok) {
        cerr << "Неверный уровень. Доступные: DEBUG, INFO, ERROR" << endl;
        return 1;
    }

    Logger logger(argv[1], defaultLevel);
    thread logThread(loggingThread, ref(logger));

    cout << "Введите сообщения (пример: DEBUG Привет , INFO Новости , ERROR Ошибка с запуском БД):" << endl;

    string input;
    while (getline(cin, input)) {
        if (input.empty()) continue;

        size_t pos = input.find(" ");
        LogLevel level = defaultLevel;
        string message;

        if (pos != string::npos) {
            string levelStr = input.substr(0, pos);
            message = input.substr(pos + 1);

            bool parsed;
            level = parseLogLevel(levelStr, parsed);
            if (!parsed) {
                message = input;
                level = defaultLevel;
            }
        }
        else {
            message = input;
        }

        {
            lock_guard<mutex> lock(queueMutex);
            messageQueue.push({ message, level });
        }
        cv.notify_one();
    }

    stopLogging = true;
    cv.notify_all();
    logThread.join();

    return 0;
}
