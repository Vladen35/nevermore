#pragma once

#include <string>

// Настройка кодировки UTF-8 для корректного отображения кириллицы в консоли
void configureConsoleEncoding();

// Безопасное чтение одной строки с консоли (поддержка интерактивного ввода и потоков)
std::string readConsoleLine();

// Удаление пробельных символов в начале и конце строки
std::string trimWhitespace(const std::string& text);

// Проверка, является ли строка корректной записью целого числа
bool isIntegerNumeric(const std::string& text);

// Безопасный разбор целого числа из строки (без исключений)
bool tryParseInt(const std::string& text, int& outValue);

// Проверка, является ли строка корректной записью вещественного числа
bool isDoubleNumeric(const std::string& text);

// Безопасный разбор вещественного числа из строки (без исключений)
bool tryParseDouble(const std::string& text, double& outValue);

// Проверка попадания целого числа в заданный диапазон
bool isIntInRange(int value, int minVal, int maxVal);

// Проверка попадания вещественного числа в заданный диапазон
bool isDoubleInRange(double value, double minVal, double maxVal);

// Проверка корректности текстового поля (не пустое и без разделителя файла)
bool isValidFieldText(const std::string& text);

// Запрос подтверждения необратимого действия у пользователя
bool isActionConfirmed(const std::string& prompt);

// Ввод целого числа с проверкой формата и допустимых границ
int inputIntInRange(const std::string& prompt, int minVal, int maxVal);

// Ввод вещественного числа с проверкой формата и допустимых границ
double inputDoubleInRange(const std::string& prompt, double minVal, double maxVal);

// Ввод непустой текстовой строки без запрещенных символов
std::string inputValidString(const std::string& prompt);

// Подсчет количества отображаемых символов в строке UTF-8
int countUtf8Chars(const std::string& text);

// Форматирование ячейки таблицы с выравниванием по ширине в символах UTF-8
std::string formatTableCell(const std::string& text, int targetWidth);

// Перевод строки UTF-8 (латиница и кириллица) в нижний регистр для поиска
std::string convertToLowerUtf8(const std::string& text);

// Форматирование вещественного числа с фиксированной точностью
std::string formatDoubleValue(double value);
