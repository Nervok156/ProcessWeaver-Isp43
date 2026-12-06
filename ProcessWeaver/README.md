# ProcessWeaver

Локальная система реконструкции процесса разработки и проверки соответствия (C++).

**Студент:** Копыл Илья  
**Группа:** Исп43  
**Версия:** 0.1.0

## Описание

ProcessWeaver анализирует историю Git-репозитория и задачи (Issues), восстанавливает фактический процесс разработки (As-Is), сравнивает его с целевой моделью (To-Be), выявляет отклонения и формирует рекомендации.

## Технологический стек

- C++20
- CMake ≥ 3.20
- SQLite (amalgamation)
- Git CLI
- Собственный DSL для To-Be модели
- HTML-отчёты

## Сборка

### Windows (MinGW + Ninja)
```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build

cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build