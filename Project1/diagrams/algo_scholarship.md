# Алгоритм функции `calculateStudentScholarship` (Вариант № 23)

```mermaid
flowchart TD
    Start(["Начало calculateStudentScholarship"]) --> IsBudget{"student.getStudyForm() ==<br/>STUDY_FORM_BUDGET?"}
    IsBudget -- Нет --> Res0_1["result = 0.0"]
    IsBudget -- Да --> Credits{"isAllCreditsPassed(student)<br/>(все 5 зачетов сданы)?"}
    Credits -- Нет --> Res0_2["result = 0.0"]
    Credits -- Да --> Avg{"student.calculateAverageGrade()<br/>&lt;= 5.0?"}
    Avg -- Да --> Res0_3["result = 0.0"]
    Avg -- Нет --> ExcPub{"isStudentExcellent() И<br/>publicWork == 1?"}
    ExcPub -- Да --> Res50["result = base * 1.50<br/>(надбавка 50%)"]
    ExcPub -- Нет --> Exc{"isStudentExcellent()<br/>(все отметки 9, 10)?"}
    Exc -- Да --> Res25["result = base * 1.25<br/>(надбавка 25%)"]
    Exc -- Нет --> ResBase["result = base * 1.00<br/>(базовая стипендия)"]
    Res0_1 --> Ret["Возврат result"]
    Res0_2 --> Ret
    Res0_3 --> Ret
    Res50 --> Ret
    Res25 --> Ret
    ResBase --> Ret
    Ret --> End(["Конец функции"])
```
