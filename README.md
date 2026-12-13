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


## Zadania

### 1. Obsługa błędów

Plik: `src/zad01.c` zawiera rozwiązanie zadania 3 z Lab 6.

Parser zakłada poprawne wejście. Dla `(3` nie sprawdza nawiasu zamykającego,
dla `2 + * 3` buduje węzeł z nieistniejącego tokenu, a `1/0` zwraca `inf`.
Dodaj obsługę trzech błędów, bez `exit()` (poza brakiem pamięci) i bez wycieków:

- dzielenie przez 0,
- niedomknięty nawias,
- następujące po sobie operatory (`2 + * 3`, `2 * / 3`, `* 2`).

Dodaj typ:

```c
typedef enum {
    PARSE_OK,
    ERR_MISSING_RPAREN,
    ERR_CONSECUTIVE_OPERATORS,
    ERR_MISSING_OPERAND,
    ERR_DIV_ZERO
} ParseError;
```

Zmodyfikuj funkcje:

- `parse_factor`
- `parse_term`
- `parse_expression`
- `ParseError parse_string(const char *text, Node **out);`
- `main`

Funkcje `parse_*` przy błędzie zwracają `NULL`, zwalniają już zbudowane
   poddrzewa (`left`, `inner`) i zapisują kod błędu.

Dodaj funkcje:

```c
ParseError evaluate(const Node *node, float *result);
const char *error_message(ParseError err);
```

1. `parse_factor`: token operatora zamiast liczby lub `(` ->
   `ERR_CONSECUTIVE_OPERATORS`; każdy inny token (np. koniec tekstu) ->
   `ERR_MISSING_OPERAND`; brak `)` po wyrażeniu -> `ERR_MISSING_RPAREN`.
2. `evaluate` zastępuje `calculate_node`; dzielenie przez 0 -> `ERR_DIV_ZERO`.
3. `main`: błąd parsowania wypisuje tylko `error: <komunikat>`. Błąd obliczeń
   wypisuje najpierw drzewo, potem `error: <komunikat>`.

Komunikaty:

```text
ERR_MISSING_RPAREN         missing ')'
ERR_CONSECUTIVE_OPERATORS  consecutive operators
ERR_MISSING_OPERAND        missing operand
ERR_DIV_ZERO               division by zero
```

#### Przykład użycia

```text
2 * (4 + 3)
1 / 0
10 / (5 - 5)
(3
((1 + 2) * 3
2 + * 3
2 * / 3
* 2
-3 + 5
2 * -3
2 +
q
```

Oczekiwane wyjście:

```text
(* 2.0000 (+ 4.0000 3.0000))
result: 14.0000
(/ 1.0000 0.0000)
error: division by zero
(/ 10.0000 (- 5.0000 5.0000))
error: division by zero
error: missing ')'
error: missing ')'
error: consecutive operators
error: consecutive operators
error: consecutive operators
error: consecutive operators
error: consecutive operators
error: missing operand
```

Zwróć uwagę na `2 * -3`.

### 2. Obsługa liczb ujemnych (unarny minus)

Parser nie obsługuje liczb ujemnych: `2 * -3` kończy się błędem
`consecutive operators`, a powinno zwrócić wynik mnożenie przez liczbę ujemną.

Aby obsłużyć taki przypadek należy zmienić gramatykę:

```text
expression -> term   (('+' | '-') term)*
term       -> unary  (('*' | '/') unary)*
unary      -> '-' unary | factor
factor     -> liczba | '(' expression ')'
```

Minus unarny zapisz w drzewie jako odejmowanie od zera: `-x` to `(- 0 x)`.

Dodaj funkcję:

```c
static Node *parse_unary(void);
```

`parse_unary`: jeśli bieżący token to `-`, pobierz go i wywołaj
   `parse_unary` (pozwala na `- - 4`). Wynik `NULL` przekaż wyżej. W przeciwnym
   razie zwróć węzeł `make_expression('-', make_value(0.0f), operand)`.
   Jeśli tokenem nie jest `-`, zwróć `parse_factor()`.

Zmodyfikuj funkcję:

- `parse_term`

`parse_term`: zamiast `parse_factor` wywołuj `parse_unary`,
   zarówno dla lewego, jak i prawego operandu.

#### Przykład użycia

```text
-3 + 5
2 * -3
2 - -3
-(2 + 3)
- - 4
-2.5 * 2
1 / -0
- * 2
2 * -
q
```

Oczekiwane wyjście:

```text
(+ (- 0.0000 3.0000) 5.0000)
result: 2.0000
(* 2.0000 (- 0.0000 3.0000))
result: -6.0000
(- 2.0000 (- 0.0000 3.0000))
result: 5.0000
(- 0.0000 (+ 2.0000 3.0000))
result: -5.0000
(- 0.0000 (- 0.0000 4.0000))
result: 4.0000
(* (- 0.0000 2.5000) 2.0000)
result: -5.0000
(/ 1.0000 (- 0.0000 0.0000))
error: division by zero
error: consecutive operators
error: missing operand
```
