#pragma once
#include <windows.h>
#include <string>
#include <utility>
#include <unordered_map>

struct Mode { 
    const char* icuName; 
    UINT codePage; 
    const char* label; 
};

extern const Mode modes[];
extern const size_t modeCount;
extern const size_t StartModeIndex ;
extern const int maxShift;
extern const std::unordered_map<std::string, std::pair<int, int>> artCorrectCodepage;






