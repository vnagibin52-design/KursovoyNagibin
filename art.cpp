#include "art.h"

#include <unicode/ucnv.h>
#include <fstream>
#include <sstream>

// тут я использую ICU для конвертации текста в нужную кодировку
std::string encode(const icu::UnicodeString& u, const char* encoding) {
    UErrorCode status = U_ZERO_ERROR;
    UConverter* conv = ucnv_open(encoding, &status);
    if (U_FAILURE(status)) return {};

    std::string out(u.length() * 4 + 8, '\0');
    int32_t len = ucnv_fromUChars(conv, out.data(),
                                  static_cast<int32_t>(out.size()),
                                  u.getBuffer(), u.length(), &status);
    ucnv_close(conv);
    if (U_FAILURE(status)) return {};
    out.resize(len);
    return out;
}

// читаю файл
std::string readFile(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return {};
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

// здесь работаю с сдвигом текста
std::string applyReverseShift(const std::string& data, int shift) {
    std::string result = data;
    
    for (char &c : result) {
        int val = static_cast<unsigned char>(c); 
        int newVal = val - shift;

        while (newVal < 0) newVal += 256;
        while (newVal > 255) newVal -= 256;
        
        c = static_cast<char>(newVal);
    }
    return result;
}