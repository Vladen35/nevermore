#include "input_utils.h"
#include "constants.h"

#include <iostream>
#include <sstream>
#include <iomanip>
#include <cctype>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#include <io.h>
#include <cstdio>
#endif

// Именованные константы для обработки кодировки UTF-8 и символов чисел
const unsigned int UTF8_CODEPAGE = 65001;
const int WIDE_BUFFER_SIZE = 1024;
const unsigned char UTF8_MASK_TYPE = 0xC0;
const unsigned char UTF8_CONT_VALUE = 0x80;
const unsigned char CYRILLIC_LEAD_D0 = 0xD0;
const unsigned char CYRILLIC_LEAD_D1 = 0xD1;
const unsigned char CYR_A_UPPER_START = 0x90;
const unsigned char CYR_P_UPPER_END = 0x9F;
const unsigned char CYR_R_UPPER_START = 0xA0;
const unsigned char CYR_YA_UPPER_END = 0xAF;
const unsigned char CYR_YO_UPPER = 0x81;
const unsigned char CYR_YO_LOWER = 0x91;
const unsigned char CYR_CASE_SHIFT_D0 = 0x20;
const unsigned char CYR_CASE_SHIFT_D1 = 0x20;

const char CHAR_PLUS = '+';
const char CHAR_MINUS = '-';
const char CHAR_DOT = '.';
const char CHAR_COMMA = ',';
const char CHAR_CR = '\r';
const char CHAR_LF = '\n';
const char CHAR_TAB = '\t';
const std::string ELLIPSIS_MARK = "..";
const int ELLIPSIS_LEN = 2;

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
    DWORD charsRead = ZERO_INDEX;
    if (!ReadConsoleW(consoleIn, wideBuffer, WIDE_BUFFER_SIZE - FIRST_NUMBER, &charsRead, NULL)) {
        return EMPTY_STRING;
    }
    while (charsRead > ZERO_INDEX &&
           (wideBuffer[charsRead - FIRST_NUMBER] == CHAR_CR ||
            wideBuffer[charsRead - FIRST_NUMBER] == CHAR_LF)) {
        charsRead--;
    }
    if (charsRead == ZERO_INDEX) {
        return EMPTY_STRING;
    }
    int utf8Len = WideCharToMultiByte(UTF8_CODEPAGE, ZERO_INDEX, wideBuffer,
                                      static_cast<int>(charsRead), NULL, ZERO_INDEX, NULL, NULL);
    std::string result(utf8Len, SPACE_CHAR);
    WideCharToMultiByte(UTF8_CODEPAGE, ZERO_INDEX, wideBuffer,
                        static_cast<int>(charsRead), &result[ZERO_INDEX], utf8Len, NULL, NULL);
    return result;
}
#endif

std::string readConsoleLine() {
#ifdef _WIN32
    if (_isatty(_fileno(stdin))) {
        return readWindowsInteractiveLine();
    }
#endif
    std::string line = EMPTY_STRING;
    if (!std::getline(std::cin, line)) {
        std::exit(ZERO_INDEX);
    }
    if (!line.empty() && line.back() == CHAR_CR) {
        line.pop_back();
    }
    return line;
}

// Проверка, является ли символ пробельным разделителем
static bool isSpaceCharacter(char symbol) {
    return symbol == SPACE_CHAR || symbol == CHAR_TAB || symbol == CHAR_CR || symbol == CHAR_LF;
}

std::string trimWhitespace(const std::string& text) {
    size_t startPos = ZERO_INDEX;
    while (startPos < text.size() && isSpaceCharacter(text[startPos])) {
        startPos++;
    }
    size_t endPos = text.size();
    while (endPos > startPos && isSpaceCharacter(text[endPos - FIRST_NUMBER])) {
        endPos--;
    }
    return text.substr(startPos, endPos - startPos);
}

bool isIntegerNumeric(const std::string& text) {
    std::string cleaned = trimWhitespace(text);
    if (cleaned.empty()) {
        return false;
    }
    size_t pos = ZERO_INDEX;
    if (cleaned[pos] == CHAR_MINUS || cleaned[pos] == CHAR_PLUS) {
        pos++;
    }
    if (pos >= cleaned.size()) {
        return false;
    }
    while (pos < cleaned.size()) {
        if (!std::isdigit(static_cast<unsigned char>(cleaned[pos]))) {
            return false;
        }
        pos++;
    }
    return true;
}

bool isDoubleNumeric(const std::string& text) {
    std::string cleaned = trimWhitespace(text);
    if (cleaned.empty()) {
        return false;
    }
    size_t pos = ZERO_INDEX;
    if (cleaned[pos] == CHAR_MINUS || cleaned[pos] == CHAR_PLUS) {
        pos++;
    }
    bool hasDigits = false;
    bool hasSeparator = false;
    while (pos < cleaned.size()) {
        char ch = cleaned[pos];
        if (std::isdigit(static_cast<unsigned char>(ch))) {
            hasDigits = true;
        } else if ((ch == CHAR_DOT || ch == CHAR_COMMA) && !hasSeparator) {
            hasSeparator = true;
        } else {
            return false;
        }
        pos++;
    }
    return hasDigits;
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
    int choice = inputIntInRange(prompt, CONFIRM_NO, CONFIRM_YES);
    return choice == CONFIRM_YES;
}

int inputIntInRange(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::cout << prompt;
        std::string rawInput = readConsoleLine();
        if (!isIntegerNumeric(rawInput)) {
            std::cout << ERR_INVALID_INT << NEWLINE_STR;
            continue;
        }
        try {
            int value = std::stoi(trimWhitespace(rawInput));
            if (isIntInRange(value, minVal, maxVal)) {
                return value;
            }
        } catch (...) {
        }
        std::cout << ERR_INT_OUT_OF_RANGE << NEWLINE_STR;
    }
}

// Замена запятой на точку для корректного преобразования дробного числа
static std::string normalizeDecimalString(const std::string& rawText) {
    std::string normalized = trimWhitespace(rawText);
    for (size_t i = ZERO_INDEX; i < normalized.size(); ++i) {
        if (normalized[i] == CHAR_COMMA) {
            normalized[i] = CHAR_DOT;
        }
    }
    return normalized;
}

double inputDoubleInRange(const std::string& prompt, double minVal, double maxVal) {
    while (true) {
        std::cout << prompt;
        std::string rawInput = readConsoleLine();
        if (!isDoubleNumeric(rawInput)) {
            std::cout << ERR_INVALID_DOUBLE << NEWLINE_STR;
            continue;
        }
        try {
            double value = std::stod(normalizeDecimalString(rawInput));
            if (isDoubleInRange(value, minVal, maxVal)) {
                return value;
            }
        } catch (...) {
        }
        std::cout << ERR_DOUBLE_OUT_OF_RANGE << NEWLINE_STR;
    }
}

std::string inputValidString(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string text = trimWhitespace(readConsoleLine());
        if (isValidFieldText(text)) {
            return text;
        }
        std::cout << ERR_EMPTY_OR_BAD_STRING << NEWLINE_STR;
    }
}

// Проверка, является ли байт продолжением многобайтового символа UTF-8
static bool isUtf8ContinuationByte(unsigned char byteVal) {
    return (byteVal & UTF8_MASK_TYPE) == UTF8_CONT_VALUE;
}

int countUtf8Chars(const std::string& text) {
    int count = ZERO_INDEX;
    for (size_t i = ZERO_INDEX; i < text.size(); ++i) {
        if (!isUtf8ContinuationByte(static_cast<unsigned char>(text[i]))) {
            count++;
        }
    }
    return count;
}

// Обрезка длинной строки UTF-8 по заданному количеству символов
static std::string truncateUtf8String(const std::string& text, int maxChars) {
    int seenChars = ZERO_INDEX;
    size_t pos = ZERO_INDEX;
    while (pos < text.size()) {
        if (!isUtf8ContinuationByte(static_cast<unsigned char>(text[pos]))) {
            if (seenChars == maxChars) {
                break;
            }
            seenChars++;
        }
        pos++;
    }
    return text.substr(ZERO_INDEX, pos);
}

std::string formatTableCell(const std::string& text, int targetWidth) {
    int charCount = countUtf8Chars(text);
    if (charCount > targetWidth && targetWidth > ELLIPSIS_LEN) {
        return truncateUtf8String(text, targetWidth - ELLIPSIS_LEN) + ELLIPSIS_MARK;
    }
    int spacesNeeded = targetWidth - charCount;
    if (spacesNeeded <= ZERO_INDEX) {
        return text;
    }
    return text + std::string(spacesNeeded, SPACE_CHAR);
}

std::string convertToLowerUtf8(const std::string& text) {
    std::string result = EMPTY_STRING;
    size_t i = ZERO_INDEX;
    while (i < text.size()) {
        unsigned char first = static_cast<unsigned char>(text[i]);
        if (first == CYRILLIC_LEAD_D0 && i + FIRST_NUMBER < text.size()) {
            unsigned char second = static_cast<unsigned char>(text[i + FIRST_NUMBER]);
            if (second >= CYR_A_UPPER_START && second <= CYR_P_UPPER_END) {
                result.push_back(static_cast<char>(CYRILLIC_LEAD_D0));
                result.push_back(static_cast<char>(second + CYR_CASE_SHIFT_D0));
            } else if (second >= CYR_R_UPPER_START && second <= CYR_YA_UPPER_END) {
                result.push_back(static_cast<char>(CYRILLIC_LEAD_D1));
                result.push_back(static_cast<char>(second - CYR_CASE_SHIFT_D1));
            } else if (second == CYR_YO_UPPER) {
                result.push_back(static_cast<char>(CYRILLIC_LEAD_D1));
                result.push_back(static_cast<char>(CYR_YO_LOWER));
            } else {
                result.push_back(static_cast<char>(first));
                result.push_back(static_cast<char>(second));
            }
            i += ELLIPSIS_LEN;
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
