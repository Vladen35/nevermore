# Алгоритм функции `authenticateUser`

```mermaid
flowchart TD
    Start(["Начало authenticateUser"]) --> Input["Ввод login и password с клавиатуры"]
    Input --> Find[["idx = findAccountIndexByLogin()<br/>Поиск учетной записи (без учета регистра)"]]
    Find --> CheckCreds{"idx != -1 И<br/>password совпадает?"}
    CheckCreds -- Нет --> ErrCreds["Вывод ошибки: неверные данные"]
    ErrCreds --> RetFail["Возврат -1"]
    CheckCreds -- Да --> CheckPending{"status == STATUS_PENDING?"}
    CheckPending -- Да --> ErrPending["Вывод: ожидает подтверждения"]
    ErrPending --> RetFail
    CheckPending -- Нет --> CheckBlocked{"status == STATUS_BLOCKED?"}
    CheckBlocked -- Да --> ErrBlocked["Вывод: аккаунт заблокирован"]
    ErrBlocked --> RetFail
    CheckBlocked -- Нет --> MsgOk["Вывод сообщения об успешной авторизации и роли"]
    MsgOk --> CheckPass[["checkDefaultAdminPassword()<br/>Проверка пароля 'admin'"]]
    CheckPass --> RetIdx["Возврат idx"]
    RetFail --> End(["Конец функции"])
    RetIdx --> End
```
