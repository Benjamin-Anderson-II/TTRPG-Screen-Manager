#pragma once

#include <iostream>
#include <fstream>
#include <format>
#include "types.h"

#define LOG_TYPE_ERROR       0
#define LOG_TYPE_NOTE        1
#define LOG_TYPE_FATAL_ERROR 2

#define LOG_FILE_PATH "debug/tabletop.log"
extern std::ofstream logFile;

#define LOG_MSG(type, msg, ...) log_message_explicit(type, __FILE_NAME__, __func__, msg, ##__VA_ARGS__)
#define LOG_ERR(msg, ...) log_message_explicit(LOG_TYPE_ERROR, __FILE_NAME__, __func__, msg, ##__VA_ARGS__)
#define LOG_NOTE(msg, ...) log_message_explicit(LOG_TYPE_NOTE, __FILE_NAME__, __func__, msg, ##__VA_ARGS__)
#define LOG_FATAL(msg, ...) log_message_explicit(LOG_TYPE_FATAL_ERROR, __FILE_NAME__, __func__, msg, ##__VA_ARGS__)

template <typename... Args>
void log_message_explicit(i32 type, const char *file, const char *func, std::format_string<Args...> fmt, Args&&... args) {
    std::string msg = std::format(fmt, std::forward<Args>(args)...);
    if(logFile.is_open()) {
        switch(type) {
            case LOG_TYPE_ERROR:
            logFile << "ERROR::";
            break;
            case LOG_TYPE_NOTE:
            logFile << "NOTE::";
            break;
            case LOG_TYPE_FATAL_ERROR:
            logFile << "FATAL ERROR::";
            break;
            default: break;
        }
        logFile <<file<<"::"<<func<<"::"<< msg << std::endl;
    } else
        std::cerr << "Panic! Log file is not open!!!\n";
}
