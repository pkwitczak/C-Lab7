# C-Lab7

![C](https://img.shields.io/badge/Language-C99-A8B9CC?style=flat&logo=c&logoColor=black)
![Linux](https://img.shields.io/badge/Target-Linux-FCC624?style=flat&logo=linux&logoColor=black)
![GitHub Codespaces](https://img.shields.io/badge/Environment-GitHub%20Codespaces-181717?style=flat&logo=github&logoColor=white)
![Educational](https://img.shields.io/badge/Purpose-Educational-6A5ACD?style=flat)

Siódme laboratorium z języka C, przygotowane do pracy w środowisku GitHub Codespaces.

## Cel laboratorium

Celem zajęć jest zapoznanie studenta z:

- obsługą błędów wejścia
- rozróżnieniem błędów składniowych (parsowanie) od błędów obliczeń (dzielenie przez 0)
- obsługą liczb ujemnych (rozszerzenie gramatyki)

## Struktura projektu

```text
.
├── .devcontainer/
│   └── devcontainer.json
├── .vscode/
│   ├── launch.json
│   └── tasks.json
├── src/
│   ├── zad01.c
│   └── zad02.c
├── tests/
├── build/
├── run_tests.sh
├── Makefile
└── README.md
```

## Budowanie, uruchamianie i testowanie

```bash
make TASK=zad01
make run TASK=zad01
make test TASK=zad01
make all
```

Taski VS Code: `build`, `run`, `test`, `build-all`.

Kod przygotuj w standardzie C99. Kompilacja wykorzystuje flagi:

```text
-std=c99 -Wall -Wextra -Wpedantic -g
```

Wycieki pamięci sprawdzisz poleceniem:

```bash
valgrind --leak-check=full ./build/zad01
```

## Gramatyka

Gramatyka z Lab 6 pozostaje bez zmian w zadaniu 1:

```text
expression -> term   (('+' | '-') term)*
term       -> factor (('*' | '/') factor)*
factor     -> liczba | '(' expression ')'
```

W zadaniu 2 dochodzi reguła `unary` (minus unarny). Szczegóły w opisie zadania.

## Zadania

### 1. Obsługa błędów
...