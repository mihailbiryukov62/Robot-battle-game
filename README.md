# Robot Battle Game

Лабораторные работы по ООП

Из корня репозитория:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
./build/RobotBattleGame
```

## Структура репозитория

- `include/` — объявления классов и типов;
- `source/` — реализации классов и точка входа `main.cpp`;
- `docs/requirements/` — требования лабораторных работ;
- `docs/reports/` — отчёты;
- `docs/diagrams/` — диаграммы;
