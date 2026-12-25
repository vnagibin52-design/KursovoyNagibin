#pragma once
#include <string>
#include <random>
#include <vector>

std::string pickRandomArt(const std::vector<std::string>& artFiles, std::mt19937& rng);

std::string getExeDir();

extern std::string exeDir;
extern std::vector<std::string> artFiles;

extern std::mt19937 rng;
extern std::string chosenFile;
extern std::string art;

extern size_t current;   // стартовая кодировка с которой начну игру
extern int currentCp;    // устанавливаю кодировку
extern int currentShift; // текущий сдвиг, в начале 0