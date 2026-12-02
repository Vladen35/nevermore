#pragma once

#include <vector>
#include <string>
#include "structures.h"

// Подменю поиска студентов по различным параметрам
void runSearchMenu(const std::vector<Student>& students);

// Подменю сортировки сведений о студентах
void runSortMenu(const std::vector<Student>& students);

// Меню управления учетными записями пользователей (модуль администратора)
void runAdminAccountsMenu(std::vector<Account>& accounts, const std::string& currentAdminLogin);

// Меню режима редактирования данных о студентах (модуль администратора)
void runAdminEditMenu(std::vector<Student>& students);

// Меню режима обработки данных о студентах (модуль администратора)
void runAdminProcessMenu(const std::vector<Student>& students);

// Меню работы с данными о студентах (модуль администратора)
void runAdminDataMenu(std::vector<Student>& students);

// Главное меню модуля администратора
void runAdminModule(std::vector<Account>& accounts, std::vector<Student>& students,
                    const std::string& currentAdminLogin);

// Главное меню модуля пользователя
void runUserModule(const std::vector<Student>& students);

// Главный цикл авторизации и навигации по ролям
void runAuthorizationLoop(std::vector<Account>& accounts, std::vector<Student>& students);
