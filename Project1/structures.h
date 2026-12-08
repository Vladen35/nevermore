#pragma once

#include <string>
#include "constants.h"

// Класс для хранения и валидации учетной записи пользователя
class Account {
private:
    std::string login;          // Логин пользователя (уникальный идентификатор)
    std::string password;       // Пароль для входа в систему
    int role = ROLE_USER;       // Роль: 1 - администратор, 0 - пользователь
    int status = STATUS_PENDING; // Статус: 1 - активна, 0 - ожидает подтверждения, 2 - заблокирована

public:
    Account() = default;
    Account(const std::string& login, const std::string& password, int role, int status);

    bool isAdmin() const;
    bool isActive() const;

    const std::string& getLogin() const;
    const std::string& getPassword() const;
    int getRole() const;
    int getStatus() const;

    bool setLogin(const std::string& newLogin);
    bool setPassword(const std::string& newPassword);
    bool setRole(int newRole);
    bool setStatus(int newStatus);
};

// Класс для хранения и обработки сведений о студенте
class Student {
private:
    std::string groupNumber;                // Номер учебной группы
    std::string fullName;                   // Ф.И.О. студента
    int studyForm = STUDY_FORM_PAID;        // Форма обучения: 1 - бюджетная, 0 - платная
    int credits[COUNT_OF_CREDITS]{};        // Зачеты по пяти предметам (1 - зачет, 0 - незачет)
    int examGrades[COUNT_OF_EXAMS]{};       // Оценки по четырем предметам (по 10-балльной шкале)
    int publicWork = PUBLIC_WORK_NO;        // Участие в общественной работе: 1 - активное, 0 - нет

public:
    Student() = default;

    double calculateAverageGrade() const;
    std::string studyFormStr() const;

    const std::string& getGroupNumber() const;
    const std::string& getFullName() const;
    int getStudyForm() const;
    int getCredit(int index) const;
    int getExamGrade(int index) const;
    int getPublicWork() const;

    bool setGroupNumber(const std::string& newGroup);
    bool setFullName(const std::string& newName);
    bool setStudyForm(int newForm);
    bool setCredit(int index, int value);
    bool setExamGrade(int index, int grade);
    bool setPublicWork(int value);
};
