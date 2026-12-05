# Лабораторная работа №4 — Обобщённое программирование: сортировка и контейнеры/графы

**Студент:** Момот Никита Дмитриевич  
**Группа:** 521702

## Вариант 13
- **Задание 1 (Сортировка):** `Smoothsort` (плавная сортировка Дейкстры) и `Simple pancake sort` (простая блинная сортировка) для массивов, `std::vector`, встроенных и пользовательских типов (на примере `ProductItem`).
- **Задание 2 (Графы):** *Неориентированный граф (модифицированная структура Вирта)*.

## Структура проекта

```text
lab4/
├── src/                        # Реализация нешаблонных классов (.cpp)
│   ├── ProductItem.cpp
│   └── GraphExceptions.cpp
├── include/                    # Шаблоны и объявления классов (.h)
│   ├── SmoothSort.h
│   ├── SimplePancakeSort.h
│   ├── ProductItem.h
│   ├── GraphExceptions.h
│   └── UndirectedWirthGraph.h
├── app/                        # Консольный пользовательский интерфейс (CLI)
│   └── main.cpp
├── tests/                      # Unit-тесты (GoogleTest)
│   ├── test_smooth_sort.cpp
│   ├── test_pancake_sort.cpp
│   ├── test_product_item.cpp
│   ├── test_graph_core.cpp
│   └── test_graph_iterators.cpp
├── README.md                   # Документация проекта
├── CMakeLists.txt              # Файл конфигурации сборки
└── Doxyfile                    # Конфигурация для генерации документации
```

## ProductItem (Пользовательский класс для демонстрации)
- Поля: артикул (`sku_id_`), название (`title_`), цена (`price_`), рейтинг (`rating_`).
- Полный набор операторов сравнения (`==`, `!=`, `<`, `>`, `<=`, `>=`) и потокового вывода (`<<`).
- Дополнительные функторы сравнения (`ProductByRatingDescending`, `ProductByTitleAscending`).

## Сборка из консоли (без IDE)

Проект собирается с использованием **CMake**. Нужно убедиться, что установлены CMake (≥ 3.14) и компилятор с поддержкой C++17. Библиотека тестирования GoogleTest подтягивается автоматически.

### Linux / macOS
```bash
cmake -S . -B build
cmake --build build
```

### Windows
```cmd
cmake -S . -B build
cmake --build build
```

## Запуск

После успешной сборки в папке `build` (или `build/Debug` на Windows) появятся исполняемые файлы.

**Запуск консольного меню (CLI):**
- Windows: `.\build\Debug\Lab4_Run.exe`
- Linux: `./build/Lab4_Run`

## Тестирование
Проект покрыт Unit-тестами с использованием GoogleTest (покрытие > 90%).
Поскольку тесты интегрированы в CMake (CTest), запустить их можно двумя способами из консоли:

**Способ 1: Прямой запуск**
- Windows: `.\build\Debug\Tests_Run.exe`
- Linux: `./build/Tests_Run`

**Способ 2: Через CTest**
```bash
cd build
ctest --output-on-failure
```

## Документация
Для генерации документации нужно перейти в папку `lab4` и выполнить:
```bash
doxygen Doxyfile
```
Затем открыть файл `docs/html/index.html` в браузере.

## CI/CD Pipeline
При каждом пуше или Pull Request в папке `lab4` автоматически запускается GitHub Actions workflow (`.github/workflows/lab4_ci.yml`), который выполняет:
1. Сборку проекта (CMake).
2. Запуск всех Unit-тестов и проверку покрытия кода (`gcovr` > 90%).
3. Статический анализ кода (`cppcheck`).
4. Публикацию исполняемого артефакта под Windows в Releases (при пуше тега версии `v4*`).