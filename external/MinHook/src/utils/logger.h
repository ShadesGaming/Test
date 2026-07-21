#pragma once
#include <string>

class Log
{
public:
    static void Init(const char* filename);
    static void Info(const std::string& msg);
    static void Warn(const std::string& msg);
    static void Error(const std::string& msg);
};