#pragma once

#include <string>
#include <vector>
#include "structures.h"

// Проверка существования и доступности файла для чтения
bool isFileExisting(const std::string& fileName);

// Однократная загрузка списка учетных записей пользователей из файла
std::vector<Account> loadAccountsFromFile(const std::string& fileName);

// Сохранение списка учетных записей пользователей во внешний файл
void saveAccountsToFile(const std::string& fileName, const std::vector<Account>& accounts);

// Однократная загрузка списка сведений о студентах из файла
std::vector<Student> loadStudentsFromFile(const std::string& fileName);

// Сохранение списка сведений о студентах во внешний файл
void saveStudentsToFile(const std::string& fileName, const std::vector<Student>& students);

