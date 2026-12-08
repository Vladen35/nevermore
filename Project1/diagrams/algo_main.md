# Алгоритм функции `main`

```mermaid
flowchart TD
    Start(["Начало (main)"]) --> Config[["configureConsoleEncoding()<br/>Настройка кодировки UTF-8"]]
    Config --> Banner[/"Вывод заголовка программы<br/>TITLE_APP_BANNER"/]
    Banner --> Init["Инициализация векторов<br/>accounts, students"]
    Init --> LoadAcc[["accounts = loadAccountsFromFile()<br/>Чтение файла accounts.txt"]]
    LoadAcc --> EnsureAdmin[["ensureInitialAdminAccount()<br/>Проверка первого запуска"]]
    EnsureAdmin --> LoadStud[["students = loadStudentsFromFile()<br/>Чтение файла students.txt"]]
    LoadStud --> Loop[["runAuthorizationLoop()<br/>Авторизация и работа с модулями"]]
    Loop --> Save[["saveAccountsToFile(), saveStudentsToFile()<br/>Сохранение изменений в файлы"]]
    Save --> Bye[/"Вывод сообщения завершения<br/>MSG_GOODBYE"/]
    Bye --> End(["Конец (return EXIT_SUCCESS)"])
```
