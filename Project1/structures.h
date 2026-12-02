#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <string>
#include "constants.h"

// Структура для хранения данных учетной записи пользователя
struct Account {
    std::string login;      // Логин пользователя (уникальный идентификатор)
    std::string password;   // Пароль для входа в систему
    int role;               // Роль: 1 - администратор, 0 - пользователь
    int status;             // Статус: 1 - активна, 0 - ожидает подтверждения, 2 - заблокирована
};

// Структура для хранения сведений о студенте для расчета стипендии (Вариант № 23)
struct Student {
    std::string groupNumber;            // Номер учебной группы
    std::string fullName;               // Ф.И.О. студента
    int studyForm;                      // Форма обучения: 1 - бюджетная, 0 - платная
    int credits[COUNT_OF_CREDITS];      // Зачеты по пяти предметам (1 - зачет, 0 - незачет)
    int examGrades[COUNT_OF_EXAMS];     // Оценки по четырем предметам (по 10-балльной шкале)
    int publicWork;                     // Участие в общественной работе: 1 - активное, 0 - нет
};

#endif
