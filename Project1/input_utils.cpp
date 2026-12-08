#include "input_utils.h"
#include "constants.h"

#include <cctype>
#include <cerrno>
#include <climits>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>

#ifdef _WIN32
#include <cstdio>
#include <io.h>
#include <windows.h>

const unsigned int UTF8_CODEPAGE = 65001;
const int WIDE_BUFFER_SIZE = 1024;
#endif

void configureConsoleEncoding() {
#ifdef _WIN32
    SetConsoleCP(UTF8_CODEPAGE);
    SetConsoleOutputCP(UTF8_CODEPAGE);
#endif
}

#ifdef _WIN32
// Чтение строки из интерактивной консоли Windows в UTF-8
static std::string readWindowsInteractiveLine() {
    HANDLE consoleIn = GetStdHandle(STD_INPUT_HANDLE);
    wchar_t wideBuffer[WIDE_BUFFER_SIZE];
    DWORD charsRead = 0;
    if (!ReadConsoleW(consoleIn, wideBuffer, WIDE_BUFFER_SIZE - 1, &charsRead, nullptr)) {
        return "";
    }
    while (charsRead > 0 &&
           (wideBuffer[charsRead - 1] == L'\r' ||
            wideBuffer[charsRead - 1] == L'\n')) {
        charsRead--;
    }
    if (charsRead == 0) {
        return "";
    }
    int utf8Len = WideCharToMultiByte(UTF8_CODEPAGE, 0, wideBuffer,
                                      static_cast<int>(charsRead), nullptr, 0, nullptr, nullptr);
    std::string result(utf8Len, ' ');
    WideCharToMultiByte(UTF8_CODEPAGE, 0, wideBuffer,
                        static_cast<int>(charsRead), &result[0], utf8Len, nullptr, nullptr);
    return result;
}
#endif

std::string readConsoleLine() {
#ifdef _WIN32
    if (_isatty(_fileno(stdin))) {
        return readWindowsInteractiveLine();
    }
#endif
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::exit(EXIT_SUCCESS);
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    return line;
}

std::string trimWhitespace(const std::string& text) {
    size_t startPos = 0;
    while (startPos < text.size() && std::isspace(static_cast<unsigned char>(text[startPos]))) {
        startPos++;
    }
    size_t endPos = text.size();
    while (endPos > startPos && std::isspace(static_cast<unsigned char>(text[endPos - 1]))) {
        endPos--;
    }
    return text.substr(startPos, endPos - startPos);
}

bool tryParseInt(const std::string& text, int& outValue) {
    std::string cleaned = trimWhitespace(text);
    if (cleaned.empty()) {
        return false;
    }
    size_t pos = 0;
    if (cleaned[pos] == '-' || cleaned[pos] == '+') {
        pos++;
    }
    if (pos >= cleaned.size()) {
        return false;
    }
    for (; pos < cleaned.size(); ++pos) {
        if (!std::isdigit(static_cast<unsigned char>(cleaned[pos]))) {
            return false;
        }
    }
    errno = 0;
    char* endPtr = nullptr;
    long parsed = std::strtol(cleaned.c_str(), &endPtr, 10);
    if (errno == ERANGE || endPtr == cleaned.c_str() || *endPtr != '\0') {
        return false;
    }
    if (parsed < INT_MIN || parsed > INT_MAX) {
        return false;
    }
    outValue = static_cast<int>(parsed);
    return true;
}

bool isIntegerNumeric(const std::string& text) {
    int parsed = 0;
    return tryParseInt(text, parsed);
}

// Замена запятой на точку для корректного преобразования дробного числа
static std::string normalizeDecimalString(const std::string& rawText) {
    std::string normalized = trimWhitespace(rawText);
    for (char& ch : normalized) {
        if (ch == ',') {
            ch = '.';
        }
    }
    return normalized;
}

bool tryParseDouble(const std::string& text, double& outValue) {
    std::string cleaned = normalizeDecimalString(text);
    if (cleaned.empty()) {
        return false;
    }
    size_t pos = 0;
    if (cleaned[pos] == '-' || cleaned[pos] == '+') {
        pos++;
    }
    bool hasDigits = false;
    bool hasSeparator = false;
    for (; pos < cleaned.size(); ++pos) {
        char ch = cleaned[pos];
        if (std::isdigit(static_cast<unsigned char>(ch))) {
            hasDigits = true;
        } else if (ch == '.' && !hasSeparator) {
            hasSeparator = true;
        } else {
            return false;
        }
    }
    if (!hasDigits) {
        return false;
    }
    errno = 0;
    char* endPtr = nullptr;
    double parsed = std::strtod(cleaned.c_str(), &endPtr);
    if (errno == ERANGE || endPtr == cleaned.c_str() || *endPtr != '\0' || !std::isfinite(parsed)) {
        return false;
    }
    outValue = parsed;
    return true;
}

bool isDoubleNumeric(const std::string& text) {
    double parsed = 0.0;
    return tryParseDouble(text, parsed);
}

bool isIntInRange(int value, int minVal, int maxVal) {
    return value >= minVal && value <= maxVal;
}

bool isDoubleInRange(double value, double minVal, double maxVal) {
    return value >= minVal && value <= maxVal;
}

bool isValidFieldText(const std::string& text) {
    if (text.empty()) {
        return false;
    }
    return text.find(FILE_DELIMITER) == std::string::npos;
}

bool isActionConfirmed(const std::string& prompt) {
    int choice = inputIntInRange(prompt, 0, 1);
    return choice == 1;
}

int inputIntInRange(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::cout << prompt;
        std::string rawInput = readConsoleLine();
        int value = 0;
        if (!tryParseInt(rawInput, value)) {
            std::cout << ERR_INVALID_INT << std::endl;
            continue;
        }
        if (isIntInRange(value, minVal, maxVal)) {
            return value;
        }
        std::cout << ERR_INT_OUT_OF_RANGE << std::endl;
    }
}

double inputDoubleInRange(const std::string& prompt, double minVal, double maxVal) {
    while (true) {
        std::cout << prompt;
        std::string rawInput = readConsoleLine();
        double value = 0.0;
        if (!tryParseDouble(rawInput, value)) {
            std::cout << ERR_INVALID_DOUBLE << std::endl;
            continue;
        }
        if (isDoubleInRange(value, minVal, maxVal)) {
            return value;
        }
        std::cout << ERR_DOUBLE_OUT_OF_RANGE << std::endl;
    }
}

std::string inputValidString(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string text = trimWhitespace(readConsoleLine());
        if (isValidFieldText(text)) {
            return text;
        }
        std::cout << ERR_EMPTY_OR_BAD_STRING << std::endl;
    }
}

// Проверка, является ли байт продолжением многобайтового символа UTF-8 (10xxxxxx)
static bool isUtf8ContinuationByte(unsigned char byteVal) {
    return (byteVal & 0xC0) == 0x80;
}

int countUtf8Chars(const std::string& text) {
    int count = 0;
    for (unsigned char byteVal : text) {
        if (!isUtf8ContinuationByte(byteVal)) {
            count++;
        }
    }
    return count;
}

// Обрезка длинной строки UTF-8 по заданному количеству символов
static std::string truncateUtf8String(const std::string& text, int maxChars) {
    int seenChars = 0;
    size_t pos = 0;
    while (pos < text.size()) {
        if (!isUtf8ContinuationByte(static_cast<unsigned char>(text[pos]))) {
            if (seenChars == maxChars) {
                break;
            }
            seenChars++;
        }
        pos++;
    }
    return text.substr(0, pos);
}

std::string formatTableCell(const std::string& text, int targetWidth) {
    int charCount = countUtf8Chars(text);
    if (charCount > targetWidth && targetWidth > 2) {
        return truncateUtf8String(text, targetWidth - 2) + "..";
    }
    int spacesNeeded = targetWidth - charCount;
    if (spacesNeeded <= 0) {
        return text;
    }
    return text + std::string(spacesNeeded, ' ');
}

std::string convertToLowerUtf8(const std::string& text) {
    std::string result;
    size_t i = 0;
    while (i < text.size()) {
        unsigned char first = static_cast<unsigned char>(text[i]);
        if (first == 0xD0 && i + 1 < text.size()) {
            unsigned char second = static_cast<unsigned char>(text[i + 1]);
            if (second >= 0x90 && second <= 0x9F) {
                // 'А'..'П' -> 'а'..'п' (D0 90..9F -> D0 B0..BF)
                result.push_back(static_cast<char>(0xD0));
                result.push_back(static_cast<char>(second + 0x20));
            } else if (second >= 0xA0 && second <= 0xAF) {
                // 'Р'..'Я' -> 'р'..'я' (D0 A0..AF -> D1 80..8F)
                result.push_back(static_cast<char>(0xD1));
                result.push_back(static_cast<char>(second - 0x20));
            } else if (second == 0x81) {
                // 'Ё' -> 'ё' (D0 81 -> D1 91)
                result.push_back(static_cast<char>(0xD1));
                result.push_back(static_cast<char>(0x91));
            } else {
                result.push_back(static_cast<char>(first));
                result.push_back(static_cast<char>(second));
            }
            i += 2;
        } else {
            result.push_back(static_cast<char>(std::tolower(first)));
            i++;
        }
    }
    return result;
}

std::string formatDoubleValue(double value) {
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(FLOAT_PRECISION) << value;
    return stream.str();
}
