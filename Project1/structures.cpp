#include "structures.h"

#include <iostream>

static bool isValidText(const std::string& text) {
    return !text.empty() && text.find(FILE_DELIMITER) == std::string::npos;
}

Account::Account(const std::string& login, const std::string& password, int role, int status) {
    setLogin(login);
    setPassword(password);
    setRole(role);
    setStatus(status);
}

bool Account::isAdmin() const {
    return role == ROLE_ADMIN;
}

bool Account::isActive() const {
    return status == STATUS_ACTIVE;
}

const std::string& Account::getLogin() const {
    return login;
}

const std::string& Account::getPassword() const {
    return password;
}

int Account::getRole() const {
    return role;
}

int Account::getStatus() const {
    return status;
}

bool Account::setLogin(const std::string& newLogin) {
    if (!isValidText(newLogin)) {
        std::cout << ERR_EMPTY_OR_BAD_STRING << std::endl;
        return false;
    }
    login = newLogin;
    return true;
}

bool Account::setPassword(const std::string& newPassword) {
    if (!isValidText(newPassword)) {
        std::cout << ERR_EMPTY_OR_BAD_STRING << std::endl;
        return false;
    }
    password = newPassword;
    return true;
}

bool Account::setRole(int newRole) {
    if (newRole < ROLE_USER || newRole > ROLE_ADMIN) {
        std::cout << ERR_ROLE_OUT_OF_RANGE << std::endl;
        return false;
    }
    role = newRole;
    return true;
}

bool Account::setStatus(int newStatus) {
    if (newStatus < STATUS_PENDING || newStatus > STATUS_BLOCKED) {
        std::cout << ERR_STATUS_OUT_OF_RANGE << std::endl;
        return false;
    }
    status = newStatus;
    return true;
}

double Student::calculateAverageGrade() const {
    int sumOfGrades = 0;
    for (int grade : examGrades) {
        sumOfGrades += grade;
    }
    return static_cast<double>(sumOfGrades) / static_cast<double>(COUNT_OF_EXAMS);
}

std::string Student::studyFormStr() const {
    return (studyForm == STUDY_FORM_BUDGET) ? TEXT_FORM_BUDGET : TEXT_FORM_PAID;
}

const std::string& Student::getGroupNumber() const {
    return groupNumber;
}

const std::string& Student::getFullName() const {
    return fullName;
}

int Student::getStudyForm() const {
    return studyForm;
}

int Student::getCredit(int index) const {
    if (index < 0 || index >= COUNT_OF_CREDITS) {
        std::cout << ERR_INDEX_OUT_OF_RANGE << std::endl;
        return CREDIT_FAILED;
    }
    return credits[index];
}

int Student::getExamGrade(int index) const {
    if (index < 0 || index >= COUNT_OF_EXAMS) {
        std::cout << ERR_INDEX_OUT_OF_RANGE << std::endl;
        return MIN_EXAM_GRADE;
    }
    return examGrades[index];
}

int Student::getPublicWork() const {
    return publicWork;
}

bool Student::setGroupNumber(const std::string& newGroup) {
    if (!isValidText(newGroup)) {
        std::cout << ERR_EMPTY_OR_BAD_STRING << std::endl;
        return false;
    }
    groupNumber = newGroup;
    return true;
}

bool Student::setFullName(const std::string& newName) {
    if (!isValidText(newName)) {
        std::cout << ERR_EMPTY_OR_BAD_STRING << std::endl;
        return false;
    }
    fullName = newName;
    return true;
}

bool Student::setStudyForm(int newForm) {
    if (newForm != STUDY_FORM_PAID && newForm != STUDY_FORM_BUDGET) {
        std::cout << ERR_STUDY_FORM_OUT_OF_RANGE << std::endl;
        return false;
    }
    studyForm = newForm;
    return true;
}

bool Student::setCredit(int index, int value) {
    if (index < 0 || index >= COUNT_OF_CREDITS) {
        std::cout << ERR_INDEX_OUT_OF_RANGE << std::endl;
        return false;
    }
    if (value != CREDIT_FAILED && value != CREDIT_PASSED) {
        std::cout << ERR_CREDIT_OUT_OF_RANGE << std::endl;
        return false;
    }
    credits[index] = value;
    return true;
}

bool Student::setExamGrade(int index, int grade) {
    if (index < 0 || index >= COUNT_OF_EXAMS) {
        std::cout << ERR_INDEX_OUT_OF_RANGE << std::endl;
        return false;
    }
    if (grade < MIN_EXAM_GRADE || grade > MAX_EXAM_GRADE) {
        std::cout << ERR_EXAM_GRADE_OUT_OF_RANGE << std::endl;
        return false;
    }
    examGrades[index] = grade;
    return true;
}

bool Student::setPublicWork(int value) {
    if (value != PUBLIC_WORK_NO && value != PUBLIC_WORK_YES) {
        std::cout << ERR_PUBLIC_WORK_OUT_OF_RANGE << std::endl;
        return false;
    }
    publicWork = value;
    return true;
}
