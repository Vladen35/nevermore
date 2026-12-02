#include <iostream>
#include <vector>

#include "constants.h"
#include "structures.h"
#include "input_utils.h"
#include "file_manager.h"
#include "accounts_module.h"
#include "menus.h"

// Главная функция программы расчета стипендии студентов
int main() {
    configureConsoleEncoding();
    std::cout << TITLE_APP_BANNER << NEWLINE_STR;

    // Локальные векторы для хранения данных в оперативной памяти
    std::vector<Account> accounts;
    std::vector<Student> students;

    // Однократная загрузка учетных записей и сведений о студентах из внешних файлов
    loadAccountsFromFile(FILE_OF_ACCOUNTS, accounts);
    ensureInitialAdminAccount(accounts);
    loadStudentsFromFile(FILE_OF_STUDENTS, students);

    // Запуск главного цикла авторизации и работы с модулями
    runAuthorizationLoop(accounts, students);

    // Финальное сохранение актуальных данных при завершении работы
    saveAccountsToFile(FILE_OF_ACCOUNTS, accounts);
    saveStudentsToFile(FILE_OF_STUDENTS, students);
    std::cout << MSG_GOODBYE << NEWLINE_STR;

    return MENU_EXIT;
}
