#ifndef STUDENTS_EDITOR_H
#define STUDENTS_EDITOR_H

#include <string>
#include <vector>
#include "structures.h"

// Вычисление среднего балла студента по четырем экзаменационным предметам
double calculateAverageGrade(const Student& student);

// Проверка, сданы ли у студента все пять зачетов
bool isAllCreditsPassed(const Student& student);

// Проверка, является ли студент отличником (все отметки 9 или 10)
bool isStudentExcellent(const Student& student);

// Формирование строки со сведениями о пяти зачетах студента
std::string formatCreditsList(const Student& student);

// Формирование строки с четырьмя экзаменационными оценками студента
std::string formatExamsList(const Student& student);

// Вывод таблицы со списком студентов на экран дисплея
void printStudentsTable(const std::vector<Student>& students, const std::string& titleText);

// Добавление новой записи о студенте
void addStudentRecord(std::vector<Student>& students);

// Редактирование конкретного поля выбранной записи о студенте
void editStudentRecord(std::vector<Student>& students);

// Удаление выбранной записи о студенте с запросом подтверждения
void deleteStudentRecord(std::vector<Student>& students);

#endif
