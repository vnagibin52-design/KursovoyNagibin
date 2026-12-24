#pragma once
#include <string>
#include <unicode/unistr.h> 

std::string readFile(const std::string& path);
std::string encode(const icu::UnicodeString& u, const char* encoding);
std::string applyReverseShift(const std::string& data, int shift);