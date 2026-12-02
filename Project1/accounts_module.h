#pragma once

#include <string>
#include <vector>
#include "structures.h"

// Создание учетной записи администратора по умолчанию при первом запуске программы
void ensureInitialAdminAccount(std::vector<Account>& accounts);

// Проверка уникальности логина среди существующих учетных записей
bool isLoginUnique(const std::vector<Account>& accounts, const std::string& login);

// Поиск индекса учетной записи по логину
int findAccountIndexByLogin(const std::vector<Account>& accounts, const std::string& login);

// Авторизация пользователя по логину и паролю (возвращает индекс или -1)
int authenticateUser(std::vector<Account>& accounts);

// Самостоятельная регистрация нового пользователя (с ожиданием подтверждения)
void registerNewUser(std::vector<Account>& accounts);

// Вывод таблицы всех учетных записей пользователей на экран
void printAccountsTable(const std::vector<Account>& accounts);

// Добавление новой учетной записи администратором
void addAccountByAdmin(std::vector<Account>& accounts);

// Редактирование конкретного поля учетной записи администратором
void editAccountByAdmin(std::vector<Account>& accounts, const std::string& currentAdminLogin);

// Удаление учетной записи администратором с подтверждением
void deleteAccountByAdmin(std::vector<Account>& accounts, const std::string& currentAdminLogin);

// Подтверждение или блокировка учетной записи администратором
void changeAccountStatusByAdmin(std::vector<Account>& accounts, const std::string& currentAdminLogin);
