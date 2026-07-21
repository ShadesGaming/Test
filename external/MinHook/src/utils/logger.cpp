#include "logger.h"
#include <fstream>
#include <mutex>

static std::ofstream logFile;
static std::mutex logMutex;

void Log::Init(const char* filename)
{
    logFile.open(filename, std::ios::out | std::ios::app);
}

void Log::Info(const std::string& msg)
{
    std::lock_guard<std::mutex> lock(logMutex);
    if (logFile.is_open())
        logFile << "[INFO] " << msg << std::endl;
}

void Log::Warn(const std::string& msg)
{
    std::lock_guard<std::mutex> lock(logMutex);
    if (logFile.is_open())
        logFile << "[WARN] " << msg << std::endl;
}

void Log::Error(const std::string& msg)
{
    std::lock_guard<std::mutex> lock(logMutex);
    if (logFile.is_open())
        logFile << "[ERROR] " << msg << std::endl;
}