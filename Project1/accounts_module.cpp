#include "accounts_module.h"
#include "constants.h"
#include "input_utils.h"
#include "file_manager.h"

#include <iostream>

// Получение текстового названия роли пользователя
static std::string getRoleDisplayText(int role) {
    return (role == ROLE_ADMIN) ? TEXT_ROLE_ADMIN : TEXT_ROLE_USER;
}

// Получение текстового названия статуса учетной записи
static std::string getStatusDisplayText(int status) {
    switch (status) {
        case STATUS_ACTIVE:
            return TEXT_STATUS_ACTIVE;
        case STATUS_BLOCKED:
            return TEXT_STATUS_BLOCKED;
        default:
            return TEXT_STATUS_PENDING;
    }
}

void ensureInitialAdminAccount(std::vector<Account>& accounts) {
    if (!accounts.empty()) {
        return;
    }
    Account initialAdmin(DEFAULT_ADMIN_LOGIN, DEFAULT_ADMIN_PASSWORD, ROLE_ADMIN, STATUS_ACTIVE);
    accounts.push_back(initialAdmin);
    saveAccountsToFile(FILE_OF_ACCOUNTS, accounts);
    std::cout << MSG_FIRST_RUN_NOTICE << std::endl;
}

int findAccountIndexByLogin(const std::vector<Account>& accounts, const std::string& login) {
    std::string targetLower = convertToLowerUtf8(login);
    int idx = 0;
    for (const auto& account : accounts) {
        if (convertToLowerUtf8(account.getLogin()) == targetLower) {
            return idx;
        }
        ++idx;
    }
    return NOT_FOUND_INDEX;
}

bool isLoginUnique(const std::vector<Account>& accounts, const std::string& login) {
    return findAccountIndexByLogin(accounts, login) == NOT_FOUND_INDEX;
}

// Ввод нового уникального логина с возможностью отмены (0 или пустая строка)
static std::string inputUniqueLogin(const std::vector<Account>& accounts) {
    while (true) {
        std::cout << PROMPT_LOGIN_CANCELABLE;
        std::string login = trimWhitespace(readConsoleLine());
        if (login.empty() || login == "0") {
            return "";
        }
        if (!isValidFieldText(login)) {
            std::cout << ERR_EMPTY_OR_BAD_STRING << std::endl;
            continue;
        }
        if (isLoginUnique(accounts, login)) {
            return login;
        }
        std::cout << ERR_LOGIN_EXISTS << std::endl;
    }
}

// Напоминание о необходимости смены стандартного пароля администратора
static void checkDefaultAdminPassword(std::vector<Account>& accounts, int accountIndex) {
    if (!accounts[accountIndex].isAdmin() ||
        accounts[accountIndex].getPassword() != DEFAULT_ADMIN_PASSWORD) {
        return;
    }
    std::cout << MSG_DEFAULT_PASS_WARNING << std::endl;
    if (isActionConfirmed(PROMPT_CHANGE_DEFAULT_PASS)) {
        accounts[accountIndex].setPassword(inputValidString(PROMPT_NEW_PASSWORD));
        saveAccountsToFile(FILE_OF_ACCOUNTS, accounts);
        if (accounts[accountIndex].getPassword() == DEFAULT_ADMIN_PASSWORD) {
            std::cout << MSG_DEFAULT_PASS_WARNING << std::endl;
        } else {
            std::cout << MSG_PASSWORD_CHANGED << std::endl;
        }
    } else {
        std::cout << MSG_DEFAULT_PASS_WARNING << std::endl;
    }
}

int authenticateUser(std::vector<Account>& accounts) {
    std::string login = inputValidString(PROMPT_LOGIN);
    std::string password = inputValidString(PROMPT_PASSWORD);
    int idx = findAccountIndexByLogin(accounts, login);
    if (idx == NOT_FOUND_INDEX || accounts[idx].getPassword() != password) {
        std::cout << ERR_AUTH_INVALID_CREDENTIALS << std::endl;
        return NOT_FOUND_INDEX;
    }
    if (accounts[idx].getStatus() == STATUS_PENDING) {
        std::cout << ERR_AUTH_PENDING << std::endl;
        return NOT_FOUND_INDEX;
    }
    if (accounts[idx].getStatus() == STATUS_BLOCKED) {
        std::cout << ERR_AUTH_BLOCKED << std::endl;
        return NOT_FOUND_INDEX;
    }
    std::cout << (accounts[idx].isAdmin() ? MSG_AUTH_SUCCESS_ADMIN : MSG_AUTH_SUCCESS_USER)
              << std::endl;
    checkDefaultAdminPassword(accounts, idx);
    return idx;
}

void registerNewUser(std::vector<Account>& accounts) {
    std::string login = inputUniqueLogin(accounts);
    if (login.empty()) {
        std::cout << MSG_ACTION_CANCELLED << std::endl;
        return;
    }
    std::string password = inputValidString(PROMPT_PASSWORD);
    Account newAccount(login, password, ROLE_USER, STATUS_PENDING);
    accounts.push_back(newAccount);
    saveAccountsToFile(FILE_OF_ACCOUNTS, accounts);
    std::cout << MSG_REG_SUCCESS_PENDING << std::endl;
}

void printAccountsTable(const std::vector<Account>& accounts) {
    std::string separator(ACCOUNTS_TABLE_LINE_LEN, '-');
    std::cout << MSG_ACCOUNTS_LIST_TITLE << std::endl << separator << std::endl;
    std::cout << "| " << formatTableCell(HDR_COL_NUM, WIDTH_NUM)
              << " | " << formatTableCell(HDR_COL_LOGIN, WIDTH_LOGIN)
              << " | " << formatTableCell(HDR_COL_PASSWORD, WIDTH_PASSWORD)
              << " | " << formatTableCell(HDR_COL_ROLE, WIDTH_ROLE)
              << " | " << formatTableCell(HDR_COL_STATUS, WIDTH_STATUS)
              << " |" << std::endl << separator << std::endl;
    int rowNumber = 1;
    for (const auto& account : accounts) {
        std::cout << "| "
                  << formatTableCell(std::to_string(rowNumber), WIDTH_NUM)
                  << " | " << formatTableCell(account.getLogin(), WIDTH_LOGIN)
                  << " | " << formatTableCell(account.getPassword(), WIDTH_PASSWORD)
                  << " | " << formatTableCell(getRoleDisplayText(account.getRole()), WIDTH_ROLE)
                  << " | " << formatTableCell(getStatusDisplayText(account.getStatus()), WIDTH_STATUS)
                  << " |" << std::endl;
        ++rowNumber;
    }
    std::cout << separator << std::endl;
}

void addAccountByAdmin(std::vector<Account>& accounts) {
    std::string login = inputUniqueLogin(accounts);
    if (login.empty()) {
        std::cout << MSG_ACTION_CANCELLED << std::endl;
        return;
    }
    std::string password = inputValidString(PROMPT_PASSWORD);
    int role = inputIntInRange(PROMPT_ROLE, ROLE_USER, ROLE_ADMIN);
    Account newAccount(login, password, role, STATUS_ACTIVE);
    accounts.push_back(newAccount);
    saveAccountsToFile(FILE_OF_ACCOUNTS, accounts);
    std::cout << MSG_ACCOUNT_ADDED << std::endl;
}

// Выбор номера учетной записи с проверкой границ вектора
static int selectAccountIndex(const std::vector<Account>& accounts) {
    printAccountsTable(accounts);
    std::cout << PROMPT_RECORD_NUMBER;
    std::string rawInput = readConsoleLine();
    int chosenNumber = 0;
    if (!tryParseInt(rawInput, chosenNumber)) {
        std::cout << ERR_INVALID_INT << std::endl;
        return NOT_FOUND_INDEX;
    }
    if (chosenNumber == 0) {
        std::cout << MSG_ACTION_CANCELLED << std::endl;
        return NOT_FOUND_INDEX;
    }
    if (!isIntInRange(chosenNumber, 1, static_cast<int>(accounts.size()))) {
        std::cout << ERR_INDEX_OUT_OF_BOUNDS << std::endl;
        return NOT_FOUND_INDEX;
    }
    // Перевод порядкового номера записи (1..N) в индекс вектора (0..N-1)
    return chosenNumber - 1;
}

// Обновление выбранного поля учетной записи с проверкой прав администратора
static bool isAccountFieldUpdated(std::vector<Account>& accounts, int idx,
                                  int fieldChoice, const std::string& currentAdminLogin) {
    bool isSelf = (convertToLowerUtf8(accounts[idx].getLogin()) ==
                   convertToLowerUtf8(currentAdminLogin));
    if ((fieldChoice == 1 || fieldChoice == 3) && isSelf) {
        std::cout << ERR_ADMIN_SELF_LOGIN_ROLE << std::endl;
        return false;
    }
    switch (fieldChoice) {
        case 1: {
            std::string newLogin = inputUniqueLogin(accounts);
            if (newLogin.empty()) {
                std::cout << MSG_ACTION_CANCELLED << std::endl;
                return false;
            }
            return accounts[idx].setLogin(newLogin);
        }
        case 2:
            return accounts[idx].setPassword(inputValidString(PROMPT_NEW_PASSWORD));
        case 3:
            return accounts[idx].setRole(inputIntInRange(PROMPT_ROLE, ROLE_USER, ROLE_ADMIN));
        default:
            return false;
    }
}

void editAccountByAdmin(std::vector<Account>& accounts, const std::string& currentAdminLogin) {
    int idx = selectAccountIndex(accounts);
    if (idx == NOT_FOUND_INDEX) {
        return;
    }
    std::cout << MENU_EDIT_ACCOUNT_FIELD_TEXT << std::endl;
    int fieldChoice = inputIntInRange(PROMPT_MENU_CHOICE, 0, 3);
    if (fieldChoice == 0) {
        std::cout << MSG_ACTION_CANCELLED << std::endl;
        return;
    }
    if (isAccountFieldUpdated(accounts, idx, fieldChoice, currentAdminLogin)) {
        saveAccountsToFile(FILE_OF_ACCOUNTS, accounts);
        std::cout << MSG_ACCOUNT_UPDATED << std::endl;
    }
}

void deleteAccountByAdmin(std::vector<Account>& accounts, const std::string& currentAdminLogin) {
    int idx = selectAccountIndex(accounts);
    if (idx == NOT_FOUND_INDEX) {
        return;
    }
    if (convertToLowerUtf8(accounts[idx].getLogin()) == convertToLowerUtf8(currentAdminLogin)) {
        std::cout << ERR_ADMIN_SELF_DELETE_BLOCK << std::endl;
        return;
    }
    if (!isActionConfirmed(PROMPT_CONFIRM_DELETE_ACCOUNT)) {
        std::cout << MSG_ACTION_CANCELLED << std::endl;
        return;
    }
    accounts.erase(accounts.begin() + idx);
    saveAccountsToFile(FILE_OF_ACCOUNTS, accounts);
    std::cout << MSG_ACCOUNT_DELETED << std::endl;
}

void changeAccountStatusByAdmin(std::vector<Account>& accounts, const std::string& currentAdminLogin) {
    int idx = selectAccountIndex(accounts);
    if (idx == NOT_FOUND_INDEX) {
        return;
    }
    int newStatus = inputIntInRange(PROMPT_STATUS, STATUS_ACTIVE, STATUS_BLOCKED);
    if (convertToLowerUtf8(accounts[idx].getLogin()) == convertToLowerUtf8(currentAdminLogin) &&
        newStatus == STATUS_BLOCKED) {
        std::cout << ERR_ADMIN_SELF_DELETE_BLOCK << std::endl;
        return;
    }
    accounts[idx].setStatus(newStatus);
    saveAccountsToFile(FILE_OF_ACCOUNTS, accounts);
    std::cout << MSG_STATUS_UPDATED << std::endl;
}
