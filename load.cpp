#include "config.h"
#include "art.h"
#include "load.h"

#include <windows.h>
#include <filesystem>

namespace fs = std::filesystem;

// возвращает путь к папке с exe файлом, чтобы брать картинки
std::string getExeDir() {
    char path[MAX_PATH];
    GetModuleFileNameA(nullptr, path, MAX_PATH);
    return fs::path(path).parent_path().string();
}

// Берём случайный арт из списка файлов
std::string pickRandomArt(const std::vector<std::string>& artFiles,
                                 std::mt19937& rng) {
    std::uniform_int_distribution<size_t> dist(0, artFiles.size() - 1);
    return artFiles[dist(rng)];
}

std::string exeDir = getExeDir();
std::vector<std::string> artFiles = {
    exeDir + "\\art3.txt", 
    exeDir + "\\art5.txt",    
    exeDir + "\\art6.txt",    
    exeDir + "\\art7.txt",    
};

// здесь я генерирую случайное число и вызываю функцию pickRandomArt
std::mt19937 rng(std::random_device{}());
std::string chosenFile = pickRandomArt(artFiles, rng);
std::string art = readFile(chosenFile);

size_t current = StartModeIndex;            // стартовая кодировка с которой начну игру
int currentCp = modes[current].codePage;    // устанавливаю кодировку
int currentShift = 0;                       // текущий сдвиг, в начале 0

