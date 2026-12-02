#ifndef STUDENTS_PROCESSING_H
#define STUDENTS_PROCESSING_H

#include <vector>
#include <string>
#include "structures.h"

// Расчет размера стипендии для конкретного студента при заданной базовой ставке
double calculateStudentScholarship(const Student& student, double baseScholarship);

// Определение текстовой категории начисления стипендии для студента
std::string determineScholarshipCategory(const Student& student);

// Выполнение индивидуального задания варианта № 23 (расчет стипендии бюджетников)
void executeScholarshipCalculation(const std::vector<Student>& students);

// Поиск студентов по Ф.И.О. (полному или частичному совпадению)
void findStudentsByName(const std::vector<Student>& students);

// Поиск студентов по номеру учебной группы
void findStudentsByGroup(const std::vector<Student>& students);

// Поиск студентов по форме обучения (бюджетная / платная)
void findStudentsByStudyForm(const std::vector<Student>& students);

// Поиск студентов с средним баллом не ниже заданного значения
void findStudentsByMinAverage(const std::vector<Student>& students);

// Сортировка и вывод списка студентов по Ф.И.О. в алфавитном порядке
void sortStudentsByName(const std::vector<Student>& students);

// Сортировка и вывод списка студентов по номеру группы
void sortStudentsByGroup(const std::vector<Student>& students);

// Сортировка и вывод списка студентов по убыванию среднего балла
void sortStudentsByAverageDesc(const std::vector<Student>& students);

// Сортировка и вывод списка студентов по возрастанию среднего балла
void sortStudentsByAverageAsc(const std::vector<Student>& students);

#endif
