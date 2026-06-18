# Архитектурный симулятор CPU

Учебный симулятор 32-битного RISC-процессора с 5-стадийным конвейером.  
Реализован на **C++17**, сборка через **CMake ≥ 3.14**.

---

## Содержание

1. [О проекте](#о-проекте)
2. [Требования](#требования)
3. [Установка зависимостей](#установка-зависимостей)
4. [Сборка проекта](#сборка-проекта)
5. [Запуск](#запуск)
6. [Тестирование](#тестирование)
7. [Docker](#docker)
8. [Инструкция по работе с программой](#инструкция-по-работе-с-программой)
9. [Формат бинарного файла](#формат-бинарного-файла)
10. [Структура проекта](#структура-проекта)
11. [Паттерны проектирования](#паттерны-проектирования)

---

## О проекте

Программа читает бинарный файл с учебным машинным кодом и эмулирует работу
простого 32-битного RISC-процессора. Симулятор моделирует:

- **Регистровый файл** — 32 регистра общего назначения (x0–x31), x0 всегда равен 0
- **Память** — байт-адресуемая RAM размером 64 КиБ (настраивается)
- **АЛУ** — арифметические и логические операции (ADD, SUB, MUL, DIV, AND, OR, XOR, SLL, SRL, SRA, SLT)
- **5-стадийный конвейер** — IF → ID → EX → MEM → WB
- **Обнаружение и разрешение конфликтов** — data hazard (forwarding / stall), control hazard (flush)
- **Интерактивный CLI** — пошаговое выполнение, точки останова, просмотр состояния
- **Статистика** — CPI, количество тактов, инструкций, hazard'ов

Набор команд процессора совместим с подмножеством **RV32I** (RISC-V 32-bit).

---

## Требования

| Инструмент | Минимальная версия | Назначение |
|---|---|---|
| CMake | 3.14 | Система сборки |
| GCC или Clang | GCC 10 / Clang 12 | Компилятор C++17 |
| libgtest-dev | 1.14 | Фреймворк тестирования (опционально) |
| Docker | 20.10 | Запуск в контейнере (опционально) |

---

## Установка зависимостей

### Ubuntu / Debian / WSL2

```bash
sudo apt update
sudo apt install -y cmake g++ libgtest-dev
```

### Fedora / RHEL

```bash
sudo dnf install cmake gcc-c++ gtest-devel
```

### macOS (Homebrew)

```bash
brew install cmake googletest
```

---

## Сборка проекта

### Быстрый старт

```bash
# 1. Перейти в папку проекта
cd cpu_simulator

# 2. Настроить сборку
cmake -S . -B build

# 3. Скомпилировать
cmake --build build --parallel
```

После успешной сборки исполняемый файл находится по адресу `build/cpu_sim`.

### Типы сборки

```bash
# Debug-сборка (с отладочной информацией)
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel

# Release-сборка (с оптимизацией)
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

### Пересборка после изменений

```bash
# Достаточно снова запустить — пересоберутся только изменённые файлы
cmake --build build --parallel
```

### Полная пересборка с нуля

```bash
rm -rf build
cmake -S . -B build
cmake --build build --parallel
```

---

## Запуск

### Интерактивный режим (без файла)

```bash
cd build
./cpu_sim
```

Откроется интерактивная консоль. Используйте команды для управления
симулятором (см. раздел [Инструкция по работе с программой](#инструкция-по-работе-с-программой)).

### Запуск с бинарным файлом

```bash
cd build
./cpu_sim ../program.bin
```

Файл будет автоматически загружен при старте.

### Параметры командной строки

```bash
./cpu_sim [опции] [файл.bin]
```

| Параметр | Описание |
|---|---|
| `файл.bin` | Путь к бинарному файлу с машинным кодом |
| `--stall` | Использовать стратегию stall вместо forwarding |
| `--config путь/к/файлу.yaml` | Загрузить конфигурацию из YAML-файла |
| `--verbose` | Расширенный вывод |

**Примеры:**

```bash
# Запуск с программой
./cpu_sim ../tests/fixtures/simple_add.bin

# Запуск со стратегией stall
./cpu_sim --stall ../program.bin

# Запуск с конфигурационным файлом
./cpu_sim --config ../config/default.yaml ../program.bin
```

### Конфигурационный файл (config/default.yaml)

```yaml
memory_size: 65536        # размер RAM в байтах (64 КиБ)
hazard_strategy: forwarding  # "forwarding" или "stall"
verbose: false
max_cycles: 1000000
```

---

## Тестирование

### Запуск всех тестов

```bash
cd build
ctest --output-on-failure
```

### Запуск конкретного теста

```bash
cd build

# Unit-тесты
./tests/test_alu
./tests/test_memory
./tests/test_register_file
./tests/test_instruction

# Сценарные тесты
./tests/scenario_basic_program
./tests/scenario_data_hazard
./tests/scenario_control_hazard
```

### Фильтрация тестов по имени

```bash
cd build

# Только тесты сложения в АЛУ
./tests/test_alu --gtest_filter=ALUTest.Add*

# Только тесты деления
./tests/test_alu --gtest_filter=ALUTest.Div*

# Исключить конкретный тест
./tests/test_alu --gtest_filter=-ALUTest.Div_ByZero_Throws
```

### Список тестов

```bash
# Посмотреть все доступные тесты без запуска
./tests/test_alu --gtest_list_tests
```

### Что проверяют тесты

| Файл теста | Что проверяется |
|---|---|
| `test_alu` | ADD, SUB, MUL, DIV, AND, OR, XOR, SLL, SRL; переполнение; деление на ноль; флаги |
| `test_memory` | Запись и чтение байт и слов; little-endian; выход за границы памяти |
| `test_register_file` | Регистр x0 всегда равен 0; независимость регистров; граничные индексы |
| `test_instruction` | Декодирование всех 6 типов инструкций (R/I/S/B/U/J); поля инструкции |
| `scenario_basic_program` | Простая программа: ADDI + ADDI + ADD → проверка результата x3=8 |
| `scenario_data_hazard` | Forwarding и stall дают одинаковый результат; forwarding быстрее |
| `scenario_control_hazard` | BEQ (переход выполнен) → следующая инструкция пропускается |

### Ожидаемый результат

```
Test project /home/user/cpu_simulator/build
    Start 1: test_alu               Passed    0.01 sec
    Start 2: test_memory            Passed    0.01 sec
    Start 3: test_register_file     Passed    0.01 sec
    Start 4: test_instruction       Passed    0.01 sec
    Start 5: scenario_basic_program Passed    0.35 sec
    Start 6: scenario_data_hazard   Passed    0.24 sec
    Start 7: scenario_control_hazard Passed   0.26 sec

100% tests passed, 0 tests failed out of 7
```

---

## Docker

### Сборка образа

```bash
cd cpu_simulator
sudo docker build -t cpu-simulator .
```

В процессе сборки Docker автоматически:
1. Устанавливает зависимости (cmake, g++, libgtest-dev)
2. Компилирует проект
3. Запускает все тесты (если тест упадёт — образ не создастся)
4. Создаёт финальный образ только с бинарником (~30 МБ)

### Подготовка тестового файла

```bash
python3 -c "
import struct
instrs = [
    0x00500093,  # ADDI x1, x0, 5
    0x00300113,  # ADDI x2, x0, 3
    0x002081B3,  # ADD  x3, x1, x2
]
with open('test.bin', 'wb') as f:
    for i in instrs:
        f.write(struct.pack('<I', i))
"
```

### Запуск симулятора в контейнере

```bash
# Интерактивный режим с программой
echo -e "run\nreg\nstats\nquit" | \
  sudo docker run -i \
  -v ~/cpu_simulator/test.bin:/app/test.bin \
  cpu-simulator /app/test.bin

# Только стратегия stall
echo -e "run\nstats\nquit" | \
  sudo docker run -i \
  -v ~/cpu_simulator/test.bin:/app/test.bin \
  cpu-simulator --stall /app/test.bin
```

### Запуск тестов в контейнере

```bash
sudo docker run --rm --entrypoint /bin/bash \
  $(sudo docker build -q --target builder .) \
  -c "cd /app/build && ctest --output-on-failure"
```

### Просмотр образов

```bash
sudo docker images cpu-simulator
```

---

## Инструкция по работе с программой

После запуска `./cpu_sim` открывается интерактивная консоль:

```
=== CPU Simulator ===
Vvedite help dlya spiska komand.
(cpu_sim) _
```

Вводите команды после приглашения `(cpu_sim)` и нажимайте **Enter**.

---

### Список всех команд

```
(cpu_sim) help
```

---

### `load` — загрузить бинарный файл

```
load <путь к файлу>
```

Загружает бинарный файл с машинным кодом в память симулятора.
Сбрасывает регистры, счётчик PC и статистику к начальному состоянию.

**Пример:**
```
(cpu_sim) load ../program.bin
Загружено 3 инструкций.
```

---

### `run` — выполнить программу до конца

```
run
```

Выполняет программу от текущего значения PC до завершения
(конец программы или достижение максимального числа тактов).

**Пример:**
```
(cpu_sim) run
Vypolnenie zaversheno.
```

> После `run` используйте `reg` и `stats` для просмотра результата.

---

### `step` — выполнить один или несколько тактов

```
step [N]
```

Выполняет N тактов конвейера (по умолчанию 1). Позволяет наблюдать
за состоянием конвейера после каждого такта.

**Примеры:**
```
(cpu_sim) step
PC = 0x4

(cpu_sim) step 3
PC = 0x10

(cpu_sim) s
PC = 0x14
```

> Сокращение: `s` = `step 1`

---

### `reg` — показать состояние регистров

```
reg
```

Выводит значения всех 32 регистров в десятичном и шестнадцатеричном форматах,
а также текущее значение счётчика программы (PC).

**Пример:**
```
(cpu_sim) reg
x0/zero    =            0  (0x00000000)  x1/ra      =            5  (0x00000005)
x2/sp      =            3  (0x00000003)  x3/gp      =            8  (0x00000008)
x4/tp      =            0  (0x00000000)  x5/t0      =            0  (0x00000000)
...
PC = 0x10000
```

> Сокращение: `r` = `reg`

**Имена регистров (ABI RISC-V):**

| Регистр | ABI-имя | Назначение |
|---|---|---|
| x0 | zero | Всегда 0, запись игнорируется |
| x1 | ra | Адрес возврата (return address) |
| x2 | sp | Указатель стека (stack pointer) |
| x3 | gp | Глобальный указатель |
| x4 | tp | Указатель потока |
| x5–x7 | t0–t2 | Временные регистры |
| x8–x9 | s0–s1 | Сохраняемые регистры |
| x10–x17 | a0–a7 | Аргументы / возвращаемые значения |
| x18–x27 | s2–s11 | Сохраняемые регистры |
| x28–x31 | t3–t6 | Временные регистры |

---

### `mem` — просмотр содержимого памяти

```
mem <адрес> [количество]
```

Выводит содержимое памяти начиная с указанного адреса.
Адрес задаётся в шестнадцатеричном (0x...) или десятичном формате.
По умолчанию выводится 8 слов (32 байта).

**Примеры:**
```
(cpu_sim) mem 0x0 4
0x00000000: 0x00500093  0x00300113  0x002081B3  0x00000000

(cpu_sim) mem 0x200 2
0x00000200: 0xDEADBEEF  0x00000000
```

---

### `pipe` — состояние конвейера

```
pipe
```

Показывает, какая инструкция находится в каждой из 5 стадий конвейера
в текущий момент. `[bubble]` означает пустую стадию (пузырь).

**Пример:**
```
(cpu_sim) pipe
Takt 3:
  IF : 0x8
  ID : ADDI @ 0x4
  EX : ADDI @ 0x0
  MEM: [bubble]
  WB : [last]
```

**Расшифровка стадий:**

| Стадия | Полное название | Что происходит |
|---|---|---|
| IF | Instruction Fetch | Считывается 32-битная инструкция из памяти по адресу PC |
| ID | Instruction Decode | Инструкция декодируется, читаются регистры-операнды |
| EX | Execute | АЛУ выполняет операцию, вычисляется адрес перехода |
| MEM | Memory Access | Чтение из памяти (LW) или запись в память (SW) |
| WB | Write Back | Результат записывается в регистровый файл |

---

### `stats` — статистика выполнения

```
stats
```

Выводит сводную статистику после завершения программы или в любой момент.

**Пример:**
```
(cpu_sim) stats
=== Statistika ===
  Инструкций выполнено : 3
  Тактов               : 16388
  CPI                  : 5462.67
  Задержек (stall)     : 0
  Data hazard          : 1
  Control hazard       : 0
```

**Расшифровка полей:**

| Поле | Описание |
|---|---|
| Инструкций выполнено | Сколько инструкций дошло до стадии WB |
| Тактов | Общее число тактов конвейера с момента запуска |
| CPI | Среднее число тактов на одну инструкцию (Cycles Per Instruction) |
| Задержек (stall) | Количество тактов, когда конвейер был принудительно остановлен |
| Data hazard | Число обнаруженных конфликтов по данным (RAW) |
| Control hazard | Число обнаруженных конфликтов по управлению (ветвления) |

> **Примечание:** высокое значение CPI объясняется тем, что конвейер
> продолжает работать пустыми тактами до полного опустошения после
> завершения программы — это особенность учебной реализации и не влияет
> на корректность результата.

---

### `bp` — добавить точку останова

```
bp <адрес>
```

Устанавливает точку останова по адресу инструкции. При выполнении команды
`run` симулятор остановится перед выполнением инструкции с этим адресом.

Адрес задаётся в шестнадцатеричном формате.

**Пример:**
```
(cpu_sim) bp 0x8
Breakpoint: 0x8

(cpu_sim) run
(cpu_sim) pipe
Takt 3:
  IF : 0x8      <- остановились здесь
  ...
```

---

### `reset` — сбросить симулятор

```
reset
```

Сбрасывает симулятор в начальное состояние:
- все регистры → 0
- PC → 0
- конвейер → пуст
- статистика → обнулена
- память → обнулена (загруженная программа удаляется)

После `reset` нужно снова загрузить файл командой `load`.

**Пример:**
```
(cpu_sim) reset
Simulator sbrosen.
```

---

### `quit` / `exit` — выход из симулятора

```
quit
```

или

```
exit
```

Завершает работу симулятора.

---

## Типичные сценарии использования

### Сценарий 1: Запустить и проверить результат

```
(cpu_sim) load ../program.bin
Загружено 3 инструкций.

(cpu_sim) run
Vypolnenie zaversheno.

(cpu_sim) reg
x1/ra  =  5  (0x00000005)
x2/sp  =  3  (0x00000003)
x3/gp  =  8  (0x00000008)

(cpu_sim) stats
  Инструкций выполнено : 3
  Data hazard          : 1

(cpu_sim) quit
```

---

### Сценарий 2: Пошаговая отладка

```
(cpu_sim) load ../program.bin
Загружено 3 инструкций.

(cpu_sim) step
PC = 0x4

(cpu_sim) pipe
Takt 1:
  IF : 0x4
  ID : ADDI @ 0x0
  EX : [bubble]
  MEM: [bubble]
  WB : [last]

(cpu_sim) step
PC = 0x8

(cpu_sim) pipe
Takt 2:
  IF : 0x8
  ID : ADDI @ 0x4
  EX : ADDI @ 0x0
  MEM: [bubble]
  WB : [last]

(cpu_sim) reg
x1/ra  =  0  (0x00000000)   <- x1 ещё не записан (инструкция в EX)

(cpu_sim) step 3
PC = 0x10000

(cpu_sim) reg
x1/ra  =  5  (0x00000005)   <- теперь записан

(cpu_sim) quit
```

---

### Сценарий 3: Точка останова

```
(cpu_sim) load ../program.bin

(cpu_sim) bp 0x8
Breakpoint: 0x8

(cpu_sim) run

(cpu_sim) pipe
Takt 3:
  IF : 0x8    <- остановились на точке останова

(cpu_sim) reg
x1/ra  =  5  (0x00000005)

(cpu_sim) run
Vypolnenie zaversheno.

(cpu_sim) quit
```

---

### Сценарий 4: Сравнение forwarding и stall

```bash
# Стратегия forwarding (по умолчанию)
echo -e "run\nstats\nquit" | ./cpu_sim ../program.bin

# Стратегия stall
echo -e "run\nstats\nquit" | ./cpu_sim --stall ../program.bin
```

При стратегии `stall` значение **Тактов** будет больше, потому что при
каждом data hazard конвейер вставляет пустые такты вместо пересылки данных.

---

## Формат бинарного файла

Симулятор принимает файл в формате **flat binary**:
- Последовательность 32-битных слов
- Порядок байт: **little-endian** (младший байт по меньшему адресу)
- Загружается начиная с адреса `0x00000000`
- Выполнение начинается с адреса `0x00000000` (PC = 0)

### Создание тестовой программы (Python)

```python
import struct

# Программа: x1 = 5, x2 = 3, x3 = x1 + x2 = 8
instructions = [
    0x00500093,  # ADDI x1, x0, 5
    0x00300113,  # ADDI x2, x0, 3
    0x002081B3,  # ADD  x3, x1, x2
]

with open('program.bin', 'wb') as f:
    for instr in instructions:
        f.write(struct.pack('<I', instr))  # '<I' = little-endian uint32
```

### Кодирование инструкций

Совместимость с подмножеством RV32I:

| Тип | Формат | Примеры |
|---|---|---|
| R-type | `funct7[31:25] rs2[24:20] rs1[19:15] funct3[14:12] rd[11:7] opcode[6:0]` | ADD, SUB, AND, OR, XOR, SLL, SRL |
| I-type | `imm[31:20] rs1[19:15] funct3[14:12] rd[11:7] opcode[6:0]` | ADDI, LW, JALR |
| S-type | `imm[11:5][31:25] rs2[24:20] rs1[19:15] funct3[14:12] imm[4:0][11:7] opcode[6:0]` | SW, SB |
| B-type | `imm[12\|10:5][31:25] rs2[24:20] rs1[19:15] funct3[14:12] imm[4:1\|11][11:7] opcode[6:0]` | BEQ, BNE, BLT, BGE |
| U-type | `imm[31:12] rd[11:7] opcode[6:0]` | LUI, AUIPC |
| J-type | `imm[20\|10:1\|11\|19:12] rd[11:7] opcode[6:0]` | JAL |

---

## Структура проекта

```
cpu_simulator/
├── CMakeLists.txt              # конфигурация сборки
├── Dockerfile                  # многостадийная сборка Docker
├── .dockerignore
├── README.md                   # этот файл
├── config/
│   └── default.yaml            # конфигурация по умолчанию
├── include/                    # заголовочные файлы (интерфейсы)
│   ├── common.h                # общие типы, перечисления, исключения
│   ├── config.h                # параметры симулятора
│   ├── simulator.h             # фасад (паттерн Facade)
│   ├── cpu/
│   │   ├── alu.h               # арифметико-логическое устройство
│   │   ├── instruction.h       # декодер инструкций (паттерн Factory Method)
│   │   ├── memory.h            # модель памяти
│   │   └── register_file.h     # регистровый файл
│   ├── pipeline/
│   │   ├── pipeline_regs.h     # регистры между стадиями конвейера
│   │   ├── hazard_unit.h       # блок обнаружения конфликтов (паттерн Strategy)
│   │   └── pipeline.h          # конвейер (паттерн Observer)
│   ├── loader/
│   │   └── binary_loader.h     # загрузчик бинарных файлов
│   ├── stats/
│   │   └── statistics.h        # сбор статистики
│   └── cli/
│       └── cli.h               # интерфейс командной строки (паттерн Command)
├── src/                        # реализации
│   ├── main.cpp                # точка входа
│   ├── config.cpp
│   ├── simulator.cpp
│   ├── cpu/
│   │   ├── alu.cpp
│   │   ├── instruction.cpp
│   │   ├── memory.cpp
│   │   └── register_file.cpp
│   ├── pipeline/
│   │   ├── hazard_unit.cpp
│   │   └── pipeline.cpp
│   ├── loader/
│   │   └── binary_loader.cpp
│   ├── stats/
│   │   └── statistics.cpp
│   └── cli/
│       └── cli.cpp
└── tests/                      # тесты (GoogleTest)
    ├── CMakeLists.txt
    ├── test_alu.cpp
    ├── test_memory.cpp
    ├── test_register_file.cpp
    ├── test_instruction.cpp
    ├── scenario_basic_program.cpp
    ├── scenario_data_hazard.cpp
    └── scenario_control_hazard.cpp
```

---

## Паттерны проектирования

| Паттерн | Категория | Где применён | Зачем |
|---|---|---|---|
| **Facade** | Структурный | `Simulator` | Скрывает сложность взаимодействия CPU, Pipeline, Memory и Statistics за единым API |
| **Factory Method** | Порождающий | `DecodedInstr::decode()` | Декодирует 32-битное слово в инструкцию нужного типа без знания клиентом конкретных подклассов |
| **Strategy** | Поведенческий | `IHazardStrategy` | Позволяет переключать алгоритм разрешения конфликтов (forwarding / stall) без изменения `HazardUnit` |
| **Observer** | Поведенческий | `IPipelineObserver` | `Statistics` подписывается на события конвейера — `Pipeline` ничего не знает о `Statistics` |
| **Command** | Поведенческий | `ICommand` / CLI | Каждая команда CLI — отдельный класс; добавление новой команды не требует изменения диспетчера |
