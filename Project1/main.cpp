#include <cstdlib>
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
    std::cout << TITLE_APP_BANNER << std::endl;

    // Однократная загрузка учетных записей и сведений о студентах из внешних файлов
    std::vector<Account> accounts = loadAccountsFromFile(FILE_OF_ACCOUNTS);
    ensureInitialAdminAccount(accounts);
    std::vector<Student> students = loadStudentsFromFile(FILE_OF_STUDENTS);

    // Запуск главного цикла авторизации и работы с модулями
    runAuthorizationLoop(accounts, students);

    // Финальное сохранение актуальных данных при завершении работы
    saveAccountsToFile(FILE_OF_ACCOUNTS, accounts);
    saveStudentsToFile(FILE_OF_STUDENTS, students);
    std::cout << MSG_GOODBYE << std::endl;

    return EXIT_SUCCESS;
}
