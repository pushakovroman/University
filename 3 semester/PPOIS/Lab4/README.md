# Лабораторная работа №4 (Вариант 7) — Обобщённые алгоритмы сортировки и шаблонный контейнер неориентированного графа

Реализация Лабораторной работы №4 по курсу **ППОИС** на языке **C++17** (пространство имён `lab4`).

Проект состоит из двух независимых частей, объединённых библиотекой `lab4_lib`, консольным приложением `Lab4App.exe` (`lab4_app`) и набором модульных тестов `lab4_tests` на базе **UnitTest++**:

1. **Часть 1 (Сортировки, Вариант 7):**
   - обобщённая шаблонная сортировка Шелла (`lab4::shell_sort`) с последовательностью шагов Циуры;
   - обобщённая устойчивая поразрядная сортировка LSD (`lab4::lsd_radix_sort`) с поддержкой целых (знаковых и беззнаковых), вещественных чисел IEEE-754, строк переменной длины `std::string` и пользовательских типов;
   - пользовательский класс предметной области `lab4::Product` и механизм извлечения ключей `lab4::RadixKeyTraits<T>`.
2. **Часть 2 (Неориентированный граф, Вариант 7 — 2.1.7):**
   - STL-совместимый шаблонный контейнер `lab4::UndirectedGraph<T>` с приватным внутренним представлением на **упорядоченных списках вершин и канонизированных рёбер**;
   - 4 вида двунаправленных итераторов в 4 модификациях (`mutable`, `const`, `reverse`, `const_reverse`) — итого 16 типов итераторов;
   - вывод в поток `operator<<` через итераторы графа и `std::for_each`;
   - иерархия собственных классов исключений от `lab4::GraphException`.

---

## Структура проекта

```text
Lab4/
├── CMakeLists.txt                   # Конфигурация CMake (C++17, /MT в Release, /W4 /utf-8)
├── README.md                        # Документация проекта
├── Lab4App.exe                      # Автономный Release-исполняемый файл для Windows (после сборки)
├── include/
│   ├── RadixKeyTraits.hpp           # Traits и DefaultRadixKey для извлечения ключей LSD Radix sort
│   ├── Product.hpp                  # Пользовательский класс lab4::Product и RadixKeyTraits<Product>
│   ├── ShellSort.hpp                # Шаблонная сортировка Шелла (lab4::shell_sort)
│   ├── LsdRadixSort.hpp             # Устойчивая LSD поразрядная сортировка (lab4::lsd_radix_sort)
│   ├── Sorting.hpp                  # Объединяющий заголовок Части 1
│   ├── GraphExceptions.hpp          # Иерархия исключений графа (GraphException и 6 наследников)
│   └── UndirectedGraph.hpp          # Шаблонный контейнер lab4::UndirectedGraph<T> и итераторы
├── src/
│   ├── Product.cpp                  # Реализация методов и операторов lab4::Product
│   ├── GraphExceptions.cpp          # Реализация конструкторов классов исключений графа
│   └── main.cpp                     # Интерактивное консольное меню (UTF-8, поддержка двойного клика)
├── tests/
│   └── test_lab4.cpp                # Модульные тесты UnitTest++ (покрытие > 90%)
└── third_party/
    └── UnitTest++/
        └── UnitTest++.h             # Локальный заголовок фреймворка UnitTest++
```

---

## Часть 1. Алгоритмы сортировки (`include/Sorting.hpp`)

Общий заголовок `Sorting.hpp` подключает `RadixKeyTraits.hpp`, `Product.hpp`, `ShellSort.hpp` и `LsdRadixSort.hpp`.

### 1.1. Сортировка Шелла (`lab4::shell_sort`)

Реализована в `include/ShellSort.hpp` на основе **последовательности шагов Марцина Циуры (Ciura)**:

- Базовая последовательность: `1, 4, 10, 23, 57, 132, 301, 701, 1750`.
- Для массивов размером более `1750` элементов последовательность автоматически расширяется по рекуррентной формуле `gap = (gap * 9) / 4` с защитой от целочисленного переполнения `std::size_t`.
- Перестановка элементов выполняется через перемещения (`std::move`), без лишних копирований.

**Сложность и свойства:**
- Лучший случай: $O(n \log n)$.
- Средний (эмпирический для последовательности Циуры): $\approx O(n^{1.25})$.
- Худший случай: $O(n^2)$ (ограничен структурой шагов).
- Дополнительная память: $O(1)$ (плюс $O(\log n)$ на хранение списка шагов).
- Устойчивость: **неустойчивая** (in-place).

**Перегрузки `lab4::shell_sort`:**

| Перегрузка | Описание |
| :--- | :--- |
| `shell_sort(RandomIt first, RandomIt last, Compare comp = std::less<>{})` | Сортировка диапазона итераторов произвольного доступа `[first, last)` |
| `shell_sort(T* data, std::size_t count, Compare comp = std::less<>{})` | Сортировка сырого массива; безопасно обрабатывает `data == nullptr` и `count <= 1` |
| `shell_sort(T (&arr)[N], Compare comp = std::less<>{})` | Сортировка C-массива фиксированного размера `N` |
| `shell_sort(std::vector<T, Alloc>& vec, Compare comp = std::less<>{})` | Сортировка контейнера `std::vector` |

Все перегрузки защищены SFINAE-предикатом `is_shell_comparator_v<Compare>`, исключающим целочисленные типы и указатели на данные из роли компаратора, чтобы вызов `shell_sort(c_arr, count)` однозначно выбирал перегрузку `(T*, std::size_t)` без конфликта с `(T (&)[N], Compare)`.

---

### 1.2. Поразрядная сортировка LSD (`lab4::lsd_radix_sort`)

Реализована в `include/LsdRadixSort.hpp` совместно с `include/RadixKeyTraits.hpp`.

**Принцип работы:**
- **Устойчивая (stable)** сортировка от младшего разряда к старшему (Least Significant Digit) по **8 бит за проход**.
- Ключи извлекаются однократно с помощью `KeyExtractor` (по умолчанию `lab4::DefaultRadixKey`, делегирующий `lab4::RadixKeyTraits<T>::extract`).
- Все проходы сортировки подсчётом выполняются над индексным массивом `std::vector<std::size_t> order`, после чего выполняется финальная циклическая перестановка элементов на месте (`apply_permutation` через `std::move`). Это минимизирует перемещения тяжёлых пользовательских объектов и гарантирует устойчивость.
- Для числовых ключей реализована оптимизация пропуска прохода (`all_in_one_bucket`), если все элементы имеют одинаковый байт в текущем разряде.

**Поддерживаемые типы ключей:**

| Тип ключа | Кодирование / обработка | Корзины и проходы |
| :--- | :--- | :--- |
| `bool` | Преобразуется в `std::uint8_t` (`0` или `1`) без вызова `std::make_unsigned_t<bool>` | 256 корзин, 1 проход |
| Беззнаковые целые (`uint8_t`..`uint64_t`, `unsigned`, `size_t`) | Прямое побайтовое разложение | 256 корзин, `sizeof(Key)` проходов |
| Знаковые целые (`int8_t`..`int64_t`, `int`, `long`, `long long`, `char`) | Приведение к `std::make_unsigned_t<Key>` + инверсия знакового бита (`^ sign_bit`), что сохраняет порядок и безопасно для `INT_MIN` / `LLONG_MIN` без UB | 256 корзин, `sizeof(Key)` проходов |
| Вещественные IEEE-754 (`float`, `double`) | Копирование битов через `std::memcpy` в `uint32_t` / `uint64_t`; канонизация `-0.0` в `+0.0` в ключе (сохраняет устойчивость и порядок `-0.0`/`+0.0` как у `std::stable_sort`, не изменяя сами элементы); для отрицательных чисел инвертируются все биты (`~bits`), для неотрицательных — только знаковый бит (`bits ^ sign_bit`) | 256 корзин, 4 (`float`) или 8 (`double`) проходов |
| Строки переменной длины (`std::string`) | Проходы справа налево от `max_len - 1` до `0`: корзина `0` обозначает конец строки (`char_idx >= s.size()`), корзины `1..256` соответствуют `static_cast<unsigned char>(s[char_idx]) + 1`. Точно воспроизводит `std::string::operator<`, включая пустые строки, встроенные `'\0'` и UTF-8 кириллицу | 257 корзин, `max_len` проходов |
| Пользовательские классы (напр., `lab4::Product`) | Через специализацию `lab4::RadixKeyTraits<T>` (ключ по умолчанию) или переданный `KeyExtractor` (лямбда/функтор, возвращающий любой поддерживаемый тип ключа) | Зависит от типа извлечённого ключа |

**Сложность:**
- Для $k$-байтных числовых ключей: время $O(k \cdot (n + 256))$, память $O(n)$.
- Для строк максимальной длины $L$: время $O(L \cdot (n + 257))$, память $O(n + \sum |s_i|)$.

**Перегрузки `lab4::lsd_radix_sort`:**

| Перегрузка | Описание |
| :--- | :--- |
| `lsd_radix_sort(RandomIt first, RandomIt last, KeyExtractor key_ext = DefaultRadixKey{})` | Сортировка диапазона `[first, last)` |
| `lsd_radix_sort(T* data, std::size_t count, KeyExtractor key_ext = DefaultRadixKey{})` | Сортировка буфера `[data, data + count)` (безопасно при `data == nullptr` или `count <= 1`) |
| `lsd_radix_sort(T (&arr)[N], KeyExtractor key_ext = DefaultRadixKey{})` | Сортировка C-массива фиксированного размера `N` |
| `lsd_radix_sort(std::vector<T, Alloc>& vec, KeyExtractor key_ext = DefaultRadixKey{})` | Сортировка контейнера `std::vector` |

---

### 1.3. Пользовательский класс `lab4::Product`

Описан в `include/Product.hpp`, реализован в `src/Product.cpp`.

- **Приватные поля:** `std::uint32_t id_`, `std::string name_`, `double price_`, `int quantity_`.
- **Конструкторы:**
  - `Product()` — значения по умолчанию: `id = 0`, `name = "Unnamed"`, `price = 0.0`, `quantity = 0`;
  - `Product(std::uint32_t id, std::string name, double price, int quantity)`.
- **Геттеры (`const noexcept`):** `id()`, `name()`, `price()`, `quantity()`.
- **Операторы сравнения:** `==`, `!=`, `<`, `<=`, `>`, `>=` (строгий лексикографический порядок по кортежу `(id_, name_, price_, quantity_)`).
- **Вывод в поток:** `operator<<` в формате `Product{#101, "Мышь", 79.9, 30}`.
- **Интеграция с `lsd_radix_sort`:**
  - Специализация `RadixKeyTraits<Product>` по умолчанию извлекает `p.id()` (`std::uint32_t`).
  - С помощью лямбда-экстрактора можно устойчиво сортировать товары по `price()` (`double`), `quantity()` (`int`, в том числе отрицательному) или `name()` (`std::string`):
    ```cpp
    lab4::lsd_radix_sort(products);                                                  // по id()
    lab4::lsd_radix_sort(products, [](const lab4::Product& p) { return p.price(); }); // по цене
    lab4::lsd_radix_sort(products, [](const lab4::Product& p) { return p.name(); });  // по имени
    ```

---

## Часть 2. Неориентированный граф `lab4::UndirectedGraph<T>` (`include/UndirectedGraph.hpp`)

Реализация задания **2.1.7 (Вариант 7)**: шаблонный контейнер простого неориентированного графа (без петель и кратных рёбер) с одним параметром шаблона `T` (тип метки вершины, поддерживающий `<` и `==`).

### 2.1. Внутреннее представление

Внутреннее представление полностью инкапсулировано (`private`) и не раскрывается наружу:

- `std::vector<T> vertices_` — **упорядоченный список вершин** (строго отсортирован по `<`, без дубликатов; корректно поддерживает изолированные вершины).
- `std::vector<edge_type> edges_` — **упорядоченный список рёбер** (строго отсортирован по `<`, без дубликатов и петель); каждое неориентированное ребро хранится в каноническом виде `(min(u, v), max(u, v))`.

Благодаря канонизации и сортировке:
- неориентированные пары `(u, v)` и `(v, u)` обрабатываются полностью симметрично;
- проверка присутствия вершины (`has_vertex`) и ребра (`has_edge`) выполняется бинарным поиском за $O(\log V)$ и $O(\log E)$;
- два графа с одинаковым множеством вершин и рёбер имеют идентичное внутреннее состояние независимо от порядка вставки, что гарантирует корректность операторов сравнения `==`, `!=`, `<`, `>`, `<=`, `>=`;
- обход смежных вершин `adjacent_vertices_*` автоматически проходит соседей в строго возрастающем порядке, а `operator*()` возвращает настоящую ссылку `const T&` на элемент внутри `edges_`.

### 2.2. Псевдонимы типов (`using`)

| Категория | Псевдоним (`using`) | Тип |
| :--- | :--- | :--- |
| Основные контейнерные | `value_type`, `vertex_type` | `T` |
| | `edge_type` | `std::pair<T, T>` |
| | `size_type` | `std::size_t` |
| | `difference_type` | `std::ptrdiff_t` |
| | `reference`, `const_reference` | `const T&` |
| | `pointer`, `const_pointer` | `const T*` |
| Стандартные итераторы (вершины) | `iterator`, `const_iterator` | `vertex_iterator`, `const_vertex_iterator` |
| | `reverse_iterator`, `const_reverse_iterator` | `reverse_vertex_iterator`, `const_reverse_vertex_iterator` |
| Итераторы вершин | `vertex_iterator`, `const_vertex_iterator`, `reverse_vertex_iterator`, `const_reverse_vertex_iterator` | `VertexIterator<false/true>` и `std::reverse_iterator<...>` |
| Итераторы рёбер | `edge_iterator`, `const_edge_iterator`, `reverse_edge_iterator`, `const_reverse_edge_iterator` | `EdgeIterator<false/true>` и `std::reverse_iterator<...>` |
| Итераторы инцидентных рёбер | `incident_edge_iterator`, `const_incident_edge_iterator`, `reverse_incident_edge_iterator`, `const_reverse_incident_edge_iterator` | `IncidentEdgeIterator<false/true>` и `std::reverse_iterator<...>` |
| Итераторы смежных вершин | `adjacent_vertex_iterator`, `const_adjacent_vertex_iterator`, `reverse_adjacent_vertex_iterator`, `const_reverse_adjacent_vertex_iterator` | `AdjacentVertexIterator<false/true>` и `std::reverse_iterator<...>` |

### 2.3. Основные методы и операторы

| Метод / оператор | Назначение и поведение |
| :--- | :--- |
| `UndirectedGraph()` | Конструктор по умолчанию (пустой граф) |
| `UndirectedGraph(const UndirectedGraph&)` / `UndirectedGraph(UndirectedGraph&&)` | Глубокое копирование / перемещение (Rule of 5) |
| `~UndirectedGraph()` | Деструктор |
| `operator=(const UndirectedGraph&)` / `operator=(UndirectedGraph&&)` | Копирующее и перемещающее присваивание с защитой от самоприсваивания |
| `empty()` / `clear()` | Проверка на пустоту / полная очистка вершин и рёбер |
| `==`, `!=`, `<`, `>`, `<=`, `>=` | Сравнение графов (лексикографически по `vertices_`, затем по `edges_`) |
| `vertex_count()` / `edge_count()` | Количество вершин и рёбер в графе |
| `has_vertex(v)` / `contains_vertex(v)` | Проверка присутствия вершины `v` ($O(\log V)$) |
| `has_edge(u, v)` / `contains_edge(u, v)` | Неориентированная проверка присутствия ребра `{u, v}` ($O(\log E)$; для `u == v` возвращает `false`) |
| `vertex_degree(v)` | Степень вершины `v` (число инцидентных рёбер); бросает `VertexNotFoundException`, если `v` отсутствует |
| `edge_degree(u, v)` | Степень ребра `{u, v}` (см. формулу ниже); бросает `VertexNotFoundException` или `EdgeNotFoundException` |
| `find_vertex(v)` / `find_edge(u, v)` | Поиск вершины или ребра, возвращает итератор (или `vertices_end()` / `edges_end()` если не найдено) |
| `add_vertex(v)` | Добавление вершины в упорядоченный список; при дубликате — `DuplicateVertexException` |
| `add_edge(u, v)` | Добавление неориентированного ребра `{u, v}`; проверяет `SelfLoopException`, `VertexNotFoundException`, `DuplicateEdgeException` |
| `remove_vertex(v)` | Удаление вершины `v` и всех инцидентных ей рёбер; при отсутствии — `VertexNotFoundException` |
| `remove_edge(u, v)` | Удаление ребра `{u, v}` в любом порядке вершин; проверяет `VertexNotFoundException` и `EdgeNotFoundException` |
| `remove_vertex(pos)` / `erase_vertex(pos)` | Удаление вершины по `vertex_iterator` или `const_vertex_iterator`; возвращает итератор на следующую вершину; при невалидном/чужом итераторе — `InvalidIteratorException` |
| `remove_edge(pos)` / `erase_edge(pos)` | Удаление ребра по `edge_iterator` или `const_edge_iterator`; возвращает итератор на следующее ребро; при невалидном/чужом итераторе — `InvalidIteratorException` |

**Формула степени ребра:**

Для простого неориентированного графа без петель и кратных рёбер степень ребра $e = \{u, v\}$ определяется как количество других рёбер графа, смежных с $e$ (имеющих с ним хотя бы одну общую вершину):

$$\deg(\{u, v\}) = \deg(u) + \deg(v) - 2$$

- Для изолированного ребра (вершины степени 1): $1 + 1 - 2 = 0$.
- Для ребра в треугольнике $K_3$ (вершины степени 2): $2 + 2 - 2 = 2$.

### 2.4. Двунаправленные STL-итераторы (4 вида × 4 модификации)

Все 4 семейства итераторов имеют категорию `std::bidirectional_iterator_tag`, поддерживают `++it`, `it++`, `--it`, `it--`, `*it`, `it->`, `==`, `!=`, неявную конверсию `mutable -> const`, кросс-сравнение `mutable` с `const`, работу с алгоритмами STL (`std::distance`, `std::find`, `std::count_if`, `std::copy`, `std::for_each`, `std::next`, `std::prev`) и цикл `range-based for` (через `begin()` / `end()`).

| Вид обхода | Возвращаемый тип `*it` | Прямой (`mutable`) | Константный (`const`) | Обратный (`reverse`) | Константный обратный (`const_reverse`) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 1. Вершины графа | `const T&` | `vertices_begin()` / `vertices_end()` (и `begin()` / `end()`) | `vertices_cbegin()` / `vertices_cend()` (и `cbegin()` / `cend()`) | `vertices_rbegin()` / `vertices_rend()` (и `rbegin()` / `rend()`) | `vertices_crbegin()` / `vertices_crend()` (и `crbegin()` / `crend()`) |
| 2. Рёбра графа | `const std::pair<T, T>&` | `edges_begin()` / `edges_end()` | `edges_cbegin()` / `edges_cend()` | `edges_rbegin()` / `edges_rend()` | `edges_crbegin()` / `edges_crend()` |
| 3. Инцидентные рёбра вершины `v` | `const std::pair<T, T>&` | `incident_edges_begin(v)` / `incident_edges_end(v)` | `incident_edges_cbegin(v)` / `incident_edges_cend(v)` | `incident_edges_rbegin(v)` / `incident_edges_rend(v)` | `incident_edges_crbegin(v)` / `incident_edges_crend(v)` |
| 4. Смежные вершины вершины `v` | `const T&` | `adjacent_vertices_begin(v)` / `adjacent_vertices_end(v)` | `adjacent_vertices_cbegin(v)` / `adjacent_vertices_cend(v)` | `adjacent_vertices_rbegin(v)` / `adjacent_vertices_rend(v)` | `adjacent_vertices_crbegin(v)` / `adjacent_vertices_crend(v)` |

Методы `incident_edges_*(v)` и `adjacent_vertices_*(v)` выбрасывают `VertexNotFoundException`, если вершина `v` отсутствует в графе. Для изолированной вершины `begin == end` и `rbegin == rend`.

### 2.5. Текстовое представление (`operator<<`)

Перегруженный оператор вывода `std::ostream& operator<<(std::ostream& os, const UndirectedGraph<T>& graph)` реализован исключительно через итераторы графа (`vertices_cbegin/cend`, `edges_cbegin/cend`) и алгоритм **`std::for_each`**:

```text
UndirectedGraph(vertices=[Брест, Витебск, Минск], edges=[(Брест -- Минск), (Витебск -- Минск)])
```

### 2.6. Иерархия исключений (`include/GraphExceptions.hpp`)

Все исключения находятся в `namespace lab4` и наследуются от `std::runtime_error`:

```text
std::runtime_error
 └── lab4::GraphException
      ├── lab4::VertexNotFoundException
      ├── lab4::DuplicateVertexException
      ├── lab4::EdgeNotFoundException
      ├── lab4::DuplicateEdgeException
      ├── lab4::SelfLoopException
      └── lab4::InvalidIteratorException
```

| Класс исключения | Когда выбрасывается |
| :--- | :--- |
| `GraphException` | Базовый класс для всех исключений контейнера `UndirectedGraph` |
| `VertexNotFoundException` | Запрошенная вершина отсутствует (`vertex_degree`, `edge_degree`, `add_edge`, `remove_vertex`, `remove_edge`, `incident_edges_*`, `adjacent_vertices_*`) |
| `DuplicateVertexException` | Попытка добавить уже существующую вершину (`add_vertex`) |
| `EdgeNotFoundException` | Запрошенное ребро отсутствует (`edge_degree`, `remove_edge`) |
| `DuplicateEdgeException` | Попытка добавить уже существующее ребро (`add_edge(u, v)` или `add_edge(v, u)`) |
| `SelfLoopException` | Попытка добавить петлю `add_edge(u, u)` |
| `InvalidIteratorException` | Разыменование (`*`, `->`) или инкремент (`++`) `end()`/неинициализированного итератора, декремент (`--`) `begin()`/неинициализированного итератора, передача `end()` или итератора от другого графа в `remove_vertex`/`erase_vertex`/`remove_edge`/`erase_edge` |

---

## Сборка, тестирование и запуск

### Требования

- **C++17** (Visual Studio / MSVC x64, либо GCC/Clang);
- **CMake >= 3.15**;
- Фреймворк **UnitTest++** (при отсутствии в системе автоматически используется встроенный `third_party/UnitTest++/UnitTest++.h`).

В `CMakeLists.txt` для MSVC включены строгие предупреждения `/W4 /permissive- /utf-8` и статическая линковка рантайма `/MT` (`MultiThreaded` для Release), благодаря чему собранный `Lab4App.exe` не зависит от внешних DLL Visual C++ Redistributable.

### Сборка (Windows PowerShell + Visual Studio / MSVC)

Выполните из папки `Lab4`:

```powershell
cmake -S . -B build
cmake --build build --config Release
Copy-Item .\build\Release\lab4_app.exe .\Lab4App.exe -Force
```

*(Если `cmake` не добавлен в `PATH`, используйте путь из установки Visual Studio, например: `"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"`.)*

### Запуск модульных тестов (`lab4_tests` и `ctest`)

```powershell
.\build\Release\lab4_tests.exe
ctest --test-dir build -C Release --output-on-failure
```

Для GCC/Clang на Linux/MinGW также доступна опция покрытия кода:

```bash
cmake -S . -B build-cov -DENABLE_COVERAGE=ON
cmake --build build-cov
./build-cov/lab4_tests
```

### Запуск консольного приложения (`Lab4App.exe`)

- **Двойной клик в Проводнике Windows:** откройте `Lab4App.exe` двойным кликом. Приложение автоматически переключает консоль в кодировку **UTF-8** (`SetConsoleOutputCP(CP_UTF8)` / `SetConsoleCP(CP_UTF8)`), работает в интерактивном цикле меню и при выходе ожидает нажатия `Enter` (благодаря проверке `_isatty(_fileno(stdin))`), чтобы окно консоли не закрывалось мгновенно.
- **Запуск из терминала или через перенаправление stdin (pipe):**
  ```powershell
  .\Lab4App.exe
  ```
  или неинтерактивный прогон:
  ```powershell
  "1`n2`n5`n0" | .\Lab4App.exe
  ```
  При передаче команд через pipe `_isatty` возвращает `0`, поэтому пауза «Нажмите Enter для выхода...» автоматически пропускается и приложение корректно завершается с кодом возврата `0`.

### Пункты консольного меню (`src/main.cpp`)

1. **Демонстрация сортировок на встроенных типах** — `int` (с отрицательными, C-массив и перегрузка `(T*, count)`), `double` (с отрицательными и `-0.0`/`+0.0`), `std::string` (латиница, UTF-8 кириллица, пустая строка) обоими алгоритмами со сверкой со `std::sort`.
2. **Демонстрация сортировки класса `Product`** — C-массив и `std::vector`: Shell sort с `operator<` и пользовательским компаратором, LSD Radix sort по `id()` (через `RadixKeyTraits`), `price()`, `quantity()` (включая отрицательные значения) и `name()`.
3. **Интерактивная сортировка пользовательского набора чисел** — ввод произвольного списка `int` или `double` и сравнение результатов `shell_sort`, `lsd_radix_sort` и `std::sort`.
4. **Интерактивная работа с `UndirectedGraph<std::string>`** — подменю с загрузкой демо-графа (города Беларуси, включая изолированную вершину), добавлением/удалением вершин и рёбер, проверками `has_vertex`/`has_edge`, вычислением степени вершины и степени ребра, отображением всех 4 видов итераторов в прямом и обратном порядке, выводом через `operator<<` и очисткой графа.
5. **Демонстрация `UndirectedGraph<Product>`** — глубокое копирование, операторы сравнения `==, !=, <, <=, >, >=`, поиск и удаление вершины/ребра по итератору, обход смежных вершин и перехват всех 6 типов исключений `GraphException`.
0. **Выход**.
