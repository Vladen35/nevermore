#pragma once

#include <string>

// ==================== ИМЕНА ВНЕШНИХ ФАЙЛОВ ====================
const std::string FILE_OF_ACCOUNTS = "accounts.txt";
const std::string FILE_OF_STUDENTS = "students.txt";
const std::string FILE_OF_REPORT = "scholarship_report.txt";

// ==================== СИМВОЛЫ ФОРМАТИРОВАНИЯ И РАЗДЕЛИТЕЛИ ====================
const char FILE_DELIMITER = '|';
const char TABLE_FILL_CHAR = '-';
const char SPACE_CHAR = ' ';
const std::string EMPTY_STRING = "";
const std::string TABLE_COL_SEP = " | ";
const std::string TABLE_LEFT_BORDER = "| ";
const std::string TABLE_RIGHT_BORDER = " |";
const std::string CREDIT_SEPARATOR = " ";
const std::string GRADE_SEPARATOR = " ";
const std::string NEWLINE_STR = "\n";

// ==================== ЧИСЛОВЫЕ КОНСТАНТЫ ПРЕДМЕТНОЙ ОБЛАСТИ ====================
const int COUNT_OF_CREDITS = 5;
const int COUNT_OF_EXAMS = 4;

const int MIN_EXAM_GRADE = 1;
const int MAX_EXAM_GRADE = 10;
const int EXCELLENT_MIN_GRADE = 9;

const int STUDY_FORM_PAID = 0;
const int STUDY_FORM_BUDGET = 1;

const int CREDIT_FAILED = 0;
const int CREDIT_PASSED = 1;

const int PUBLIC_WORK_NO = 0;
const int PUBLIC_WORK_YES = 1;

const double ZERO_DOUBLE = 0.0;
const double MIN_BASE_SCHOLARSHIP = 0.01;
const double MAX_BASE_SCHOLARSHIP = 1000000.0;
const double SCHOLARSHIP_CUTOFF_AVG = 5.0;
const double BASE_RATE_FACTOR = 1.0;
const double BONUS_EXCELLENT_ONLY = 0.25;
const double BONUS_EXCELLENT_PUBLIC = 0.50;
const double MIN_AVG_INPUT = 1.0;
const double MAX_AVG_INPUT = 10.0;

// ==================== РОЛИ И СТАТУСЫ УЧЕТНЫХ ЗАПИСЕЙ ====================
const int ROLE_USER = 0;
const int ROLE_ADMIN = 1;

const int STATUS_PENDING = 0;
const int STATUS_ACTIVE = 1;
const int STATUS_BLOCKED = 2;

const std::string DEFAULT_ADMIN_LOGIN = "admin";
const std::string DEFAULT_ADMIN_PASSWORD = "admin";

// ==================== ПАРАМЕТРЫ ПАРСИНГА И ИНДЕКСАЦИИ ====================
const int ZERO_INDEX = 0;
const int FIRST_NUMBER = 1;
const int NOT_FOUND_INDEX = -1;
const int ACCOUNT_FIELDS_COUNT = 4;
const int STUDENT_FIXED_FIELDS_COUNT = 4;
const int STUDENT_TOTAL_FIELDS_COUNT = 13;

const int FIELD_IDX_ZERO = 0;
const int FIELD_IDX_ONE = 1;
const int FIELD_IDX_TWO = 2;
const int FIELD_IDX_THREE = 3;
const int STUDENT_CREDITS_START_IDX = 3;
const int STUDENT_EXAMS_START_IDX = 8;
const int STUDENT_PUBLIC_IDX = 12;

const int CONFIRM_NO = 0;
const int CONFIRM_YES = 1;
const int FLOAT_PRECISION = 2;

// ==================== КОДЫ ПУНКТОВ МЕНЮ ====================
const int MENU_EXIT = 0;
const int MENU_ITEM_ONE = 1;
const int MENU_ITEM_TWO = 2;
const int MENU_ITEM_THREE = 3;
const int MENU_ITEM_FOUR = 4;
const int MENU_ITEM_FIVE = 5;
const int MENU_ITEM_SIX = 6;

// ==================== ШИРИНЫ СТОЛБЦОВ ТАБЛИЦ ====================
const int WIDTH_NUM = 3;
const int WIDTH_LOGIN = 16;
const int WIDTH_PASSWORD = 14;
const int WIDTH_ROLE = 15;
const int WIDTH_STATUS = 22;

const int WIDTH_GROUP = 11;
const int WIDTH_NAME = 24;
const int WIDTH_FORM = 10;
const int WIDTH_CREDITS = 19;
const int WIDTH_EXAMS = 13;
const int WIDTH_AVG = 6;
const int WIDTH_PUBLIC = 8;
const int WIDTH_CATEGORY = 18;
const int WIDTH_SCHOLARSHIP = 11;

const int ACCOUNTS_TABLE_LINE_LEN = 86;
const int STUDENTS_TABLE_LINE_LEN = 119;
const int SCHOLARSHIP_TABLE_LINE_LEN = 141;

// ==================== ТЕКСТОВЫЕ МЕТКИ ПОЛЕЙ ====================
const std::string TEXT_ROLE_ADMIN = "Администратор";
const std::string TEXT_ROLE_USER = "Пользователь";

const std::string TEXT_STATUS_PENDING = "Ожидает подтвержд.";
const std::string TEXT_STATUS_ACTIVE = "Активна";
const std::string TEXT_STATUS_BLOCKED = "Заблокирована";

const std::string TEXT_FORM_BUDGET = "Бюджетная";
const std::string TEXT_FORM_PAID = "Платная";

const std::string TEXT_CREDIT_PASS = "Зач";
const std::string TEXT_CREDIT_FAIL = "Нез";

const std::string TEXT_PUBLIC_YES = "Да (1)";
const std::string TEXT_PUBLIC_NO = "Нет (0)";

const std::string TEXT_CAT_NOT_BUDGET = "Платная форма";
const std::string TEXT_CAT_DEBT = "Незачет (0%)";
const std::string TEXT_CAT_LOW_AVG = "Ср.балл<=5 (0%)";
const std::string TEXT_CAT_BONUS_50 = "Надбавка +50%";
const std::string TEXT_CAT_BONUS_25 = "Надбавка +25%";
const std::string TEXT_CAT_BASE = "Базовая (0%)";

// ==================== ЗАГОЛОВКИ ТАБЛИЦ ====================
const std::string HDR_COL_NUM = "№";
const std::string HDR_COL_LOGIN = "Логин";
const std::string HDR_COL_PASSWORD = "Пароль";
const std::string HDR_COL_ROLE = "Роль";
const std::string HDR_COL_STATUS = "Статус";

const std::string HDR_COL_GROUP = "Группа";
const std::string HDR_COL_NAME = "Ф.И.О. студента";
const std::string HDR_COL_FORM = "Форма об.";
const std::string HDR_COL_CREDITS = "Зачеты (5 предм.)";
const std::string HDR_COL_EXAMS = "Оценки (4)";
const std::string HDR_COL_AVG = "Ср.б.";
const std::string HDR_COL_PUBLIC = "Актив.";
const std::string HDR_COL_CATEGORY = "Категория";
const std::string HDR_COL_SCHOLARSHIP = "Стипендия";

// ==================== ТЕКСТЫ МЕНЮ ====================
const std::string TITLE_APP_BANNER =
    "\n============================================================\n"
    "   ПРОГРАММА РАСЧЕТА СТИПЕНДИИ СТУДЕНТОВ (ВАРИАНТ № 23)\n"
    "============================================================";

const std::string MENU_AUTH_TEXT =
    "\n---------------- ЭТАП АВТОРИЗАЦИИ ----------------\n"
    "1. Вход в систему\n"
    "2. Регистрация нового пользователя\n"
    "0. Выход из программы";

const std::string MENU_ADMIN_MAIN_TEXT =
    "\n================ МОДУЛЬ АДМИНИСТРАТОРА ================\n"
    "1. Управление учетными записями пользователей\n"
    "2. Работа с данными о студентах\n"
    "0. Выход из учетной записи (назад)";

const std::string MENU_ADMIN_ACCOUNTS_TEXT =
    "\n-------- Управление учетными записями --------\n"
    "1. Просмотр всех учетных записей\n"
    "2. Добавление новой учетной записи\n"
    "3. Редактирование учетной записи\n"
    "4. Удаление учетной записи\n"
    "5. Подтверждение / блокировка учетной записи\n"
    "0. Назад";

const std::string MENU_EDIT_ACCOUNT_FIELD_TEXT =
    "\nВыберите поле учетной записи для редактирования:\n"
    "1. Логин\n"
    "2. Пароль\n"
    "3. Роль (1 - администратор, 0 - пользователь)\n"
    "0. Отмена (назад)";

const std::string MENU_ADMIN_DATA_TEXT =
    "\n-------- Работа с данными (администратор) --------\n"
    "1. Режим редактирования данных\n"
    "2. Режим обработки данных\n"
    "0. Назад";

const std::string MENU_ADMIN_EDIT_TEXT =
    "\n-------- Режим редактирования данных --------\n"
    "1. Просмотр всех данных\n"
    "2. Добавление новой записи\n"
    "3. Редактирование записи\n"
    "4. Удаление записи\n"
    "0. Назад";

const std::string MENU_EDIT_STUDENT_FIELD_TEXT =
    "\nВыберите поле записи студента для редактирования:\n"
    "1. Номер группы\n"
    "2. Ф.И.О. студента\n"
    "3. Форма обучения (1 - бюджетная, 0 - платная)\n"
    "4. Зачеты по 5 предметам\n"
    "5. Оценки по 4 предметам\n"
    "6. Участие в общественной работе (1 - да, 0 - нет)\n"
    "0. Отмена (назад)";

const std::string MENU_ADMIN_PROCESS_TEXT =
    "\n-------- Режим обработки данных --------\n"
    "1. Индивидуальное задание (расчет стипендии бюджетников)\n"
    "2. Поиск данных\n"
    "3. Сортировка данных\n"
    "0. Назад";

const std::string MENU_USER_MAIN_TEXT =
    "\n================ МОДУЛЬ ПОЛЬЗОВАТЕЛЯ ================\n"
    "1. Просмотр всех данных\n"
    "2. Выполнение индивидуального задания (расчет стипендии)\n"
    "3. Поиск данных\n"
    "4. Сортировка данных\n"
    "0. Выход из учетной записи (назад)";

const std::string MENU_SEARCH_TEXT =
    "\n-------- Меню поиска студентов --------\n"
    "1. Поиск по Ф.И.О. студента\n"
    "2. Поиск по номеру группы\n"
    "3. Поиск по форме обучения\n"
    "4. Поиск по минимальному среднему баллу\n"
    "0. Назад";

const std::string MENU_SORT_TEXT =
    "\n-------- Меню сортировки студентов --------\n"
    "1. По алфавиту (Ф.И.О. студента)\n"
    "2. По номеру группы\n"
    "3. По убыванию среднего балла\n"
    "4. По возрастанию среднего балла\n"
    "0. Назад";

// ==================== ПОДСКАЗКИ ВВОДА ====================
const std::string PROMPT_MENU_CHOICE = "Выберите пункт меню: ";
const std::string PROMPT_LOGIN = "Введите логин: ";
const std::string PROMPT_PASSWORD = "Введите пароль: ";
const std::string PROMPT_NEW_PASSWORD = "Введите новый пароль: ";
const std::string PROMPT_ROLE = "Введите роль (1 - администратор, 0 - пользователь): ";
const std::string PROMPT_STATUS = "Выберите статус (1 - подтвердить/активировать, 2 - заблокировать): ";
const std::string PROMPT_CHANGE_DEFAULT_PASS =
    "Хотите сменить стандартный пароль администратора сейчас? (1 - Да, 0 - Нет): ";

const std::string PROMPT_RECORD_NUMBER = "Введите порядковый номер записи (0 - отмена): ";
const std::string PROMPT_CONFIRM_DELETE_ACCOUNT =
    "Вы действительно хотите удалить выбранную учетную запись? (1 - Да, 0 - Нет): ";
const std::string PROMPT_CONFIRM_DELETE_STUDENT =
    "Вы действительно хотите удалить выбранную запись о студенте? (1 - Да, 0 - Нет): ";

const std::string PROMPT_STUDENT_GROUP = "Введите номер группы (например, БПИ-23-01): ";
const std::string PROMPT_STUDENT_NAME = "Введите Ф.И.О. студента (например, Иванов И.И.): ";
const std::string PROMPT_STUDENT_FORM = "Введите форму обучения (1 - бюджетная, 0 - платная): ";
const std::string PROMPT_CREDIT_PREFIX = "Зачет по предмету №";
const std::string PROMPT_CREDIT_SUFFIX = " (1 - зачет, 0 - незачет): ";
const std::string PROMPT_EXAM_PREFIX = "Оценка по предмету №";
const std::string PROMPT_EXAM_SUFFIX = " (от 1 до 10): ";
const std::string PROMPT_PUBLIC_WORK =
    "Участие в общественной работе (1 - активное участие, 0 - неучастие): ";

const std::string PROMPT_BASE_SCHOLARSHIP = "Введите базовый размер стипендии (в рублях): ";
const std::string PROMPT_SEARCH_NAME = "Введите Ф.И.О. (или часть Ф.И.О.) искомого студента: ";
const std::string PROMPT_SEARCH_GROUP = "Введите искомый номер группы: ";
const std::string PROMPT_SEARCH_FORM = "Введите форму обучения для отбора (1 - бюджетная, 0 - платная): ";
const std::string PROMPT_SEARCH_MIN_AVG = "Введите минимальный средний балл (от 1.0 до 10.0): ";

// ==================== ИНФОРМАЦИОННЫЕ И ОШИБОЧНЫЕ СООБЩЕНИЯ ====================
const std::string MSG_FIRST_RUN_NOTICE =
    "\n[ВНИМАНИЕ] Выполняется первый вход в программу (файл учетных записей не найден или пуст).\n"
    "Создана учетная запись администратора по умолчанию: логин - admin, пароль - admin.";
const std::string MSG_DEFAULT_PASS_WARNING =
    "\n[НАПОМИНАНИЕ] У вас установлен стандартный пароль 'admin'. Рекомендуется сменить пароль для безопасности!";
const std::string MSG_PASSWORD_CHANGED = "Пароль успешно изменен.";

const std::string MSG_AUTH_SUCCESS_ADMIN = "\nАвторизация успешна. Вы вошли как Администратор.";
const std::string MSG_AUTH_SUCCESS_USER = "\nАвторизация успешна. Вы вошли как Пользователь.";
const std::string MSG_REG_SUCCESS_PENDING =
    "Регистрация выполнена успешно! Учетная запись ожидает подтверждения администратором.";
const std::string MSG_ACCOUNT_ADDED = "Новая учетная запись успешно добавлена.";
const std::string MSG_ACCOUNT_UPDATED = "Данные учетной записи успешно обновлены.";
const std::string MSG_ACCOUNT_DELETED = "Учетная запись успешно удалена.";
const std::string MSG_STATUS_UPDATED = "Статус учетной записи успешно обновлен.";

const std::string MSG_STUDENT_ADDED = "Запись о студенте успешно добавлена.";
const std::string MSG_STUDENT_UPDATED = "Запись о студенте успешно отредактирована.";
const std::string MSG_STUDENT_DELETED = "Запись о студенте успешно удалена.";
const std::string MSG_ACTION_CANCELLED = "Действие отменено пользователем.";

const std::string MSG_ACCOUNTS_LIST_TITLE = "\nСписок учетных записей пользователей:";
const std::string MSG_STUDENTS_LIST_TITLE = "\nСписок сведений о студентах:";
const std::string MSG_SEARCH_RESULTS_TITLE = "\nИнформация о найденных студентах:";
const std::string MSG_SORTED_RESULTS_TITLE = "\nОтсортированная информация о студентах:";
const std::string MSG_SCHOLARSHIP_TITLE = "\nВедомость расчета стипендии для студентов-бюджетников:";
const std::string MSG_BASE_SCHOLARSHIP_INFO = "Базовый размер стипендии (руб.): ";
const std::string MSG_TOTAL_SCHOLARSHIP_FUND = "Итоговый стипендиальный фонд (руб.): ";
const std::string MSG_RECIPIENTS_COUNT = "Количество студентов, получающих стипендию: ";
const std::string MSG_REPORT_SAVED = "Ведомость расчета стипендии также сохранена в файл: ";
const std::string MSG_GOODBYE = "\nРабота программы завершена. Все изменения сохранены.";

const std::string ERR_INVALID_INT =
    "[ОШИБКА] Введены некорректные символы! Требуется ввести целое число.";
const std::string ERR_INT_OUT_OF_RANGE =
    "[ОШИБКА] Введенное число нелогично или выходит за допустимый диапазон!";
const std::string ERR_INVALID_DOUBLE =
    "[ОШИБКА] Неверный формат числа! Введите корректное числовое значение.";
const std::string ERR_DOUBLE_OUT_OF_RANGE =
    "[ОШИБКА] Значение нелогично (должно быть положительным и в допустимых пределах)!";
const std::string ERR_EMPTY_OR_BAD_STRING =
    "[ОШИБКА] Поле не может быть пустым или содержать служебный символ '|'.";

const std::string ERR_FILE_STUDENTS_NOT_FOUND =
    "\n[ПРЕДУПРЕЖДЕНИЕ] Файл с данными студентов не существует. Он будет создан автоматически при сохранении.";
const std::string ERR_FILE_WRITE_FAILED =
    "[ОШИБКА] Не удалось открыть файл для записи: ";
const std::string ERR_AUTH_INVALID_CREDENTIALS =
    "[ОШИБКА] Неверный логин или пароль!";
const std::string ERR_AUTH_PENDING =
    "[ДОСТУП ОГРАНИЧЕН] Ваша учетная запись еще не подтверждена администратором.";
const std::string ERR_AUTH_BLOCKED =
    "[ДОСТУП ЗАПРЕЩЕН] Ваша учетная запись заблокирована администратором.";
const std::string ERR_LOGIN_EXISTS =
    "[ОШИБКА] Пользователь с таким логином уже существует! Введите уникальный логин.";
const std::string ERR_ADMIN_SELF_LOGIN_ROLE =
    "[ОШИБКА] Администратор не может изменять собственный логин или роль!";
const std::string ERR_ADMIN_SELF_DELETE_BLOCK =
    "[ОШИБКА] Администратор не может удалить или заблокировать собственную учетную запись!";
const std::string ERR_EMPTY_STUDENTS_LIST =
    "\n[ИНФОРМАЦИЯ] Список студентов пуст. Добавьте записи в режиме редактирования.";
const std::string ERR_NO_BUDGET_STUDENTS =
    "\n[ИНФОРМАЦИЯ] В списке отсутствуют студенты бюджетной формы обучения.";
const std::string ERR_NOTHING_FOUND =
    "\n[РЕЗУЛЬТАТ ПОИСКА] По заданному критерию ничего не найдено.";
const std::string ERR_INDEX_OUT_OF_BOUNDS =
    "[ОШИБКА] Номер записи выходит за пределы списка!";

