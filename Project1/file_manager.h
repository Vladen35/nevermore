#pragma once

#include <string>
#include <vector>
#include "structures.h"

// Проверка существования и доступности файла для чтения
bool isFileExisting(const std::string& fileName);

// Однократная загрузка списка учетных записей пользователей из файла
void loadAccountsFromFile(const std::string& fileName, std::vector<Account>& accounts);

// Сохранение списка учетных записей пользователей во внешний файл
void saveAccountsToFile(const std::string& fileName, const std::vector<Account>& accounts);

// Однократная загрузка списка сведений о студентах из файла
void loadStudentsFromFile(const std::string& fileName, std::vector<Student>& students);

// Сохранение списка сведений о студентах во внешний файл
void saveStudentsToFile(const std::string& fileName, const std::vector<Student>& students);

