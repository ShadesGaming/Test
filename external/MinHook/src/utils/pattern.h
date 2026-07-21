#pragma once
#include <optional>
#include <vector>
#include <string>

class Pattern
{
public:
    static std::optional<uintptr_t> Find(const char* moduleName, const char* pattern);
};