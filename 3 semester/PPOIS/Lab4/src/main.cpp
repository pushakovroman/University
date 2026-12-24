#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <io.h>
#include <cstdio>
#endif

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "Sorting.hpp"
#include "UndirectedGraph.hpp"

namespace {

std::string trim(const std::string& text) {
    std::size_t start = 0;
    while (start < text.size() &&
           std::isspace(static_cast<unsigned char>(text[start])) != 0) {
        ++start;
    }
    std::size_t end = text.size();
    while (end > start &&
           std::isspace(static_cast<unsigned char>(text[end - 1])) != 0) {
        --end;
    }
    return text.substr(start, end - start);
}

bool read_line(const std::string& prompt, std::string& out) {
    if (!prompt.empty()) {
        std::cout << prompt;
        std::cout.flush();
    }
    if (!std::getline(std::cin, out)) {
        return false;
    }
    if (!out.empty() && out.back() == '\r') {
        out.pop_back();
    }
    return true;
}

bool read_int(const std::string& prompt, int& out) {
    while (true) {
        std::string line;
        if (!read_line(prompt, line)) {
            return false;
        }
        const std::string trimmed = trim(line);
        if (trimmed.empty()) {
            std::cout << "Ошибка ввода: пустая строка. Введите целое число.\n";
            continue;
        }
        std::istringstream iss(trimmed);
        int value = 0;
        char extra = '\0';
        if ((iss >> value) && !(iss >> extra)) {
            out = value;
            return true;
        }
        std::cout << "Ошибка ввода: ожидалось целое число.\n";
    }
}

bool read_non_empty_string(const std::string& prompt, std::string& out) {
    while (true) {
        std::string line;
        if (!read_line(prompt, line)) {
            return false;
        }
        const std::string trimmed = trim(line);
        if (!trimmed.empty()) {
            out = trimmed;
            return true;
        }
        std::cout << "Ошибка ввода: значение не может быть пустым.\n";
    }
}

void print_separator(const std::string& title) {
    std::cout << "\n============================================================\n";
    std::cout << "  " << title << "\n";
    std::cout << "============================================================\n";
}

template <typename Iter>
void print_range(const std::string& label, Iter first, Iter last) {
    std::cout << label << "[";
    bool is_first = true;
    for (Iter it = first; it != last; ++it) {
        if (!is_first) {
            std::cout << ", ";
        }
        std::cout << *it;
        is_first = false;
    }
    std::cout << "]\n";
}

void print_quoted_strings(const std::string& label, const std::vector<std::string>& items) {
    std::cout << label << "[";
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << '"' << items[i] << '"';
    }
    std::cout << "]\n";
}

template <typename T>
void print_products(const std::string& title, const T& container, std::size_t count) {
    std::cout << title << "\n";
    for (std::size_t i = 0; i < count; ++i) {
        std::cout << "  [" << i << "] " << container[i] << "\n";
    }
}

void demo_builtin_sorting() {
    print_separator("1. Демонстрация сортировок на встроенных типах");

    // 1.1. Целые числа (int, включая отрицательные): C-массив и указатель+размер
    std::cout << "\n--- 1.1. Целые числа (int с отрицательными, C-массив) ---\n";
    int c_arr_shell[] = {42, -17, 0, 105, -256, 7, -1, 42, 13, -99};
    int c_arr_radix[] = {42, -17, 0, 105, -256, 7, -1, 42, 13, -99};
    int c_arr_ref[]   = {42, -17, 0, 105, -256, 7, -1, 42, 13, -99};
    constexpr std::size_t kIntCount = sizeof(c_arr_shell) / sizeof(c_arr_shell[0]);

    print_range("Исходный C-массив: ", c_arr_ref, c_arr_ref + kIntCount);

    lab4::shell_sort(c_arr_shell);
    lab4::lsd_radix_sort(c_arr_radix);
    std::sort(c_arr_ref, c_arr_ref + kIntCount);

    print_range("Shell sort:        ", c_arr_shell, c_arr_shell + kIntCount);
    print_range("LSD Radix sort:    ", c_arr_radix, c_arr_radix + kIntCount);

    const bool int_shell_ok = std::equal(c_arr_shell, c_arr_shell + kIntCount, c_arr_ref);
    const bool int_radix_ok = std::equal(c_arr_radix, c_arr_radix + kIntCount, c_arr_ref);
    std::cout << "Сверка со std::sort: Shell=" << (int_shell_ok ? "OK" : "FAIL")
              << ", LSD Radix=" << (int_radix_ok ? "OK" : "FAIL") << "\n";

    // Дополнительно: перегрузка (T*, std::size_t) и убывающий порядок в Shell sort
    std::vector<int> int_vec_ptr = {5, -10, 30, -2, 0, 14};
    std::vector<int> int_vec_ref = int_vec_ptr;
    lab4::lsd_radix_sort(int_vec_ptr.data(), int_vec_ptr.size());
    std::sort(int_vec_ref.begin(), int_vec_ref.end());
    std::cout << "Перегрузка (T*, count) для LSD Radix: "
              << (int_vec_ptr == int_vec_ref ? "OK" : "FAIL") << "\n";

    // 1.2. Вещественные числа (double, включая отрицательные и -0.0 / +0.0)
    std::cout << "\n--- 1.2. Вещественные числа (double, std::vector) ---\n";
    const std::vector<double> dbl_orig = {
        3.14, -2.71, 0.0, -0.0, -100.5, 42.25, -0.001, 0.001, 15.0, -15.0
    };
    std::vector<double> dbl_shell = dbl_orig;
    std::vector<double> dbl_radix = dbl_orig;
    std::vector<double> dbl_ref = dbl_orig;

    print_range("Исходный вектор:   ", dbl_orig.begin(), dbl_orig.end());
    lab4::shell_sort(dbl_shell);
    lab4::lsd_radix_sort(dbl_radix);
    std::sort(dbl_ref.begin(), dbl_ref.end());

    print_range("Shell sort:        ", dbl_shell.begin(), dbl_shell.end());
    print_range("LSD Radix sort:    ", dbl_radix.begin(), dbl_radix.end());
    std::cout << "Сверка со std::sort: Shell=" << (dbl_shell == dbl_ref ? "OK" : "FAIL")
              << ", LSD Radix=" << (dbl_radix == dbl_ref ? "OK" : "FAIL") << "\n";

    // 1.3. Строки переменной длины (std::string, латиница + UTF-8 кириллица + пустая строка)
    std::cout << "\n--- 1.3. Строки переменной длины (std::string, std::vector) ---\n";
    const std::vector<std::string> str_orig = {
        "banana", "apple", "", "app", "cherry", "apricot", "a",
        "Минск", "Брест", "Гродно"
    };
    std::vector<std::string> str_shell = str_orig;
    std::vector<std::string> str_radix = str_orig;
    std::vector<std::string> str_ref = str_orig;

    print_quoted_strings("Исходный вектор:   ", str_orig);
    lab4::shell_sort(str_shell.begin(), str_shell.end());
    lab4::lsd_radix_sort(str_radix.begin(), str_radix.end());
    std::sort(str_ref.begin(), str_ref.end());

    print_quoted_strings("Shell sort:        ", str_shell);
    print_quoted_strings("LSD Radix sort:    ", str_radix);
    std::cout << "Сверка со std::sort: Shell=" << (str_shell == str_ref ? "OK" : "FAIL")
              << ", LSD Radix=" << (str_radix == str_ref ? "OK" : "FAIL") << "\n";
}

void demo_product_sorting() {
    print_separator("2. Демонстрация сортировки класса lab4::Product");

    const std::vector<lab4::Product> initial = {
        lab4::Product(305u, "Монитор 27\"", 899.50, 12),
        lab4::Product(102u, "Клавиатура", 149.99, 35),
        lab4::Product(410u, "Ноутбук Pro", 2499.00, 5),
        lab4::Product(101u, "Мышь игровая", 79.90, 35),
        lab4::Product(204u, "Наушники", 149.99, -2),
        lab4::Product(150u, "SSD 1TB", 219.00, 18)
    };
    print_products("Исходный набор товаров:", initial, initial.size());

    // 2.1. C-массив Product: Shell sort (operator<) и LSD Radix sort (RadixKeyTraits по id)
    lab4::Product arr_shell[6] = {
        initial[0], initial[1], initial[2], initial[3], initial[4], initial[5]
    };
    lab4::Product arr_radix[6] = {
        initial[0], initial[1], initial[2], initial[3], initial[4], initial[5]
    };

    lab4::shell_sort(arr_shell);
    lab4::lsd_radix_sort(arr_radix);

    print_products("\n[C-массив] Shell sort (по умолчанию — operator<):", arr_shell, 6);
    print_products("\n[C-массив] LSD Radix sort (по умолчанию — RadixKeyTraits<Product> по id):",
                   arr_radix, 6);

    // 2.2. std::vector<Product>: Shell sort с компаратором (по цене по убыванию)
    std::vector<lab4::Product> by_price_desc = initial;
    auto cmp_price_desc = [](const lab4::Product& a, const lab4::Product& b) {
        if (a.price() != b.price()) {
            return a.price() > b.price();
        }
        return a.id() < b.id();
    };
    lab4::shell_sort(by_price_desc, cmp_price_desc);
    print_products("\n[std::vector] Shell sort с компаратором (price по убыванию):",
                   by_price_desc, by_price_desc.size());
    std::cout << "Проверка std::is_sorted: "
              << (std::is_sorted(by_price_desc.begin(), by_price_desc.end(), cmp_price_desc) ? "OK" : "FAIL")
              << "\n";

    // 2.3. LSD Radix sort по price() (double)
    std::vector<lab4::Product> by_price_asc = initial;
    lab4::lsd_radix_sort(by_price_asc, [](const lab4::Product& p) { return p.price(); });
    print_products("\n[std::vector] LSD Radix sort по price() (устойчиво):",
                   by_price_asc, by_price_asc.size());
    std::cout << "Проверка std::is_sorted по price: "
              << (std::is_sorted(by_price_asc.begin(), by_price_asc.end(),
                                 [](const lab4::Product& a, const lab4::Product& b) {
                                     return a.price() < b.price();
                                 })
                      ? "OK"
                      : "FAIL")
              << "\n";

    // 2.4. LSD Radix sort по quantity() (signed int, включая отрицательное значение)
    std::vector<lab4::Product> by_qty = initial;
    lab4::lsd_radix_sort(by_qty, [](const lab4::Product& p) { return p.quantity(); });
    print_products("\n[std::vector] LSD Radix sort по quantity() (включая отрицательные):",
                   by_qty, by_qty.size());
    std::cout << "Проверка std::is_sorted по quantity: "
              << (std::is_sorted(by_qty.begin(), by_qty.end(),
                                 [](const lab4::Product& a, const lab4::Product& b) {
                                     return a.quantity() < b.quantity();
                                 })
                      ? "OK"
                      : "FAIL")
              << "\n";

    // 2.5. LSD Radix sort по name() (std::string)
    std::vector<lab4::Product> by_name = initial;
    lab4::lsd_radix_sort(by_name, [](const lab4::Product& p) { return p.name(); });
    print_products("\n[std::vector] LSD Radix sort по name() (std::string):",
                   by_name, by_name.size());
    std::cout << "Проверка std::is_sorted по name: "
              << (std::is_sorted(by_name.begin(), by_name.end(),
                                 [](const lab4::Product& a, const lab4::Product& b) {
                                     return a.name() < b.name();
                                 })
                      ? "OK"
                      : "FAIL")
              << "\n";
}

template <typename NumberT>
bool run_interactive_number_sort(const std::string& type_label) {
    while (true) {
        std::string line;
        if (!read_line("Введите числа типа " + type_label +
                           " через пробел (или 'q' для возврата): ",
                       line)) {
            return false;
        }
        const std::string trimmed = trim(line);
        if (trimmed == "q" || trimmed == "Q") {
            return true;
        }
        if (trimmed.empty()) {
            std::cout << "Список пуст. Введите хотя бы одно число.\n";
            continue;
        }

        std::istringstream iss(trimmed);
        std::vector<NumberT> values;
        std::string token;
        bool parse_ok = true;
        while (iss >> token) {
            std::istringstream tok_ss(token);
            NumberT num{};
            char extra = '\0';
            if (!((tok_ss >> num) && !(tok_ss >> extra))) {
                parse_ok = false;
                break;
            }
            values.push_back(num);
        }

        if (!parse_ok || values.empty()) {
            std::cout << "Ошибка разбора чисел. Проверьте формат ввода.\n";
            continue;
        }

        std::vector<NumberT> shell_vec = values;
        std::vector<NumberT> radix_vec = values;
        std::vector<NumberT> ref_vec = values;

        lab4::shell_sort(shell_vec);
        lab4::lsd_radix_sort(radix_vec);
        std::sort(ref_vec.begin(), ref_vec.end());

        print_range("Исходный набор: ", values.begin(), values.end());
        print_range("Shell sort:     ", shell_vec.begin(), shell_vec.end());
        print_range("LSD Radix sort: ", radix_vec.begin(), radix_vec.end());
        std::cout << "Совпадение со std::sort: Shell="
                  << (shell_vec == ref_vec ? "OK" : "FAIL")
                  << ", LSD Radix=" << (radix_vec == ref_vec ? "OK" : "FAIL") << "\n";
        return true;
    }
}

bool interactive_sorting_menu() {
    print_separator("3. Интерактивная сортировка пользовательского набора");
    std::cout << "Выберите тип чисел:\n"
              << "  1 — Целые числа (int)\n"
              << "  2 — Вещественные числа (double)\n"
              << "  0 — Назад в главное меню\n";

    int choice = -1;
    if (!read_int("Ваш выбор: ", choice)) {
        return false;
    }
    switch (choice) {
        case 1:
            return run_interactive_number_sort<int>("int");
        case 2:
            return run_interactive_number_sort<double>("double");
        case 0:
            return true;
        default:
            std::cout << "Неизвестный пункт меню.\n";
            return true;
    }
}

void load_demo_string_graph(lab4::UndirectedGraph<std::string>& graph) {
    graph.clear();
    const std::vector<std::string> cities = {
        "Минск", "Брест", "Гродно", "Гомель", "Витебск", "Могилёв", "Полоцк"
    };
    for (const auto& city : cities) {
        graph.add_vertex(city);
    }
    graph.add_edge("Минск", "Брест");
    graph.add_edge("Минск", "Гродно");
    graph.add_edge("Минск", "Гомель");
    graph.add_edge("Минск", "Витебск");
    graph.add_edge("Минск", "Могилёв");
    graph.add_edge("Брест", "Гродно");
    graph.add_edge("Гомель", "Могилёв");
    graph.add_edge("Витебск", "Могилёв");
    // "Полоцк" остаётся изолированной вершиной для демонстрации degree == 0
}

void print_edge_pair(const std::pair<std::string, std::string>& e) {
    std::cout << "(" << e.first << " -- " << e.second << ")";
}

void show_all_string_graph_iterators(const lab4::UndirectedGraph<std::string>& graph,
                                     const std::string& focus_vertex) {
    std::cout << "\n--- 1) Итератор по вершинам (vertices) ---\n";
    std::cout << "  Прямой   (cbegin..cend):   ";
    bool first = true;
    for (auto it = graph.vertices_cbegin(); it != graph.vertices_cend(); ++it) {
        if (!first) {
            std::cout << ", ";
        }
        std::cout << *it;
        first = false;
    }
    std::cout << (first ? "(пусто)" : "") << "\n";

    std::cout << "  Обратный (crbegin..crend): ";
    first = true;
    for (auto it = graph.vertices_crbegin(); it != graph.vertices_crend(); ++it) {
        if (!first) {
            std::cout << ", ";
        }
        std::cout << *it;
        first = false;
    }
    std::cout << (first ? "(пусто)" : "") << "\n";

    std::cout << "\n--- 2) Итератор по рёбрам (edges) ---\n";
    std::cout << "  Прямой   (cbegin..cend):   ";
    first = true;
    for (auto it = graph.edges_cbegin(); it != graph.edges_cend(); ++it) {
        if (!first) {
            std::cout << ", ";
        }
        print_edge_pair(*it);
        first = false;
    }
    std::cout << (first ? "(пусто)" : "") << "\n";

    std::cout << "  Обратный (crbegin..crend): ";
    first = true;
    for (auto it = graph.edges_crbegin(); it != graph.edges_crend(); ++it) {
        if (!first) {
            std::cout << ", ";
        }
        print_edge_pair(*it);
        first = false;
    }
    std::cout << (first ? "(пусто)" : "") << "\n";

    if (focus_vertex.empty()) {
        return;
    }

    std::cout << "\n--- 3) Итератор по инцидентным рёбрам вершины \"" << focus_vertex << "\" ---\n";
    std::cout << "  Прямой   (cbegin..cend):   ";
    first = true;
    for (auto it = graph.incident_edges_cbegin(focus_vertex);
         it != graph.incident_edges_cend(focus_vertex); ++it) {
        if (!first) {
            std::cout << ", ";
        }
        print_edge_pair(*it);
        first = false;
    }
    std::cout << (first ? "(нет инцидентных рёбер)" : "") << "\n";

    std::cout << "  Обратный (crbegin..crend): ";
    first = true;
    for (auto it = graph.incident_edges_crbegin(focus_vertex);
         it != graph.incident_edges_crend(focus_vertex); ++it) {
        if (!first) {
            std::cout << ", ";
        }
        print_edge_pair(*it);
        first = false;
    }
    std::cout << (first ? "(нет инцидентных рёбер)" : "") << "\n";

    std::cout << "\n--- 4) Итератор по смежным вершинам вершины \"" << focus_vertex << "\" ---\n";
    std::cout << "  Прямой   (cbegin..cend):   ";
    first = true;
    for (auto it = graph.adjacent_vertices_cbegin(focus_vertex);
         it != graph.adjacent_vertices_cend(focus_vertex); ++it) {
        if (!first) {
            std::cout << ", ";
        }
        std::cout << *it;
        first = false;
    }
    std::cout << (first ? "(нет смежных вершин)" : "") << "\n";

    std::cout << "  Обратный (crbegin..crend): ";
    first = true;
    for (auto it = graph.adjacent_vertices_crbegin(focus_vertex);
         it != graph.adjacent_vertices_crend(focus_vertex); ++it) {
        if (!first) {
            std::cout << ", ";
        }
        std::cout << *it;
        first = false;
    }
    std::cout << (first ? "(нет смежных вершин)" : "") << "\n";
}

bool interactive_string_graph_menu(lab4::UndirectedGraph<std::string>& graph) {
    while (true) {
        print_separator("4. Интерактивный граф UndirectedGraph<std::string>");
        std::cout << "Текущее состояние: вершин = " << graph.vertex_count()
                  << ", рёбер = " << graph.edge_count()
                  << (graph.empty() ? " (граф пуст)" : "") << "\n\n"
                  << "  1  — Загрузить демонстрационный граф (города Беларуси)\n"
                  << "  2  — Добавить вершину\n"
                  << "  3  — Добавить ребро\n"
                  << "  4  — Удалить вершину\n"
                  << "  5  — Удалить ребро\n"
                  << "  6  — Проверить наличие вершины и ребра\n"
                  << "  7  — Вычислить степень вершины\n"
                  << "  8  — Вычислить степень ребра (deg(u) + deg(v) - 2)\n"
                  << "  9  — Показать все 4 вида итераторов (прямой и обратный)\n"
                  << "  10 — Вывести граф через operator<<\n"
                  << "  11 — Очистить граф\n"
                  << "  0  — Вернуться в главное меню\n";

        int choice = -1;
        if (!read_int("Выберите действие: ", choice)) {
            return false;
        }
        if (choice == 0) {
            return true;
        }

        try {
            switch (choice) {
                case 1: {
                    load_demo_string_graph(graph);
                    std::cout << "Демонстрационный граф загружен.\n" << graph << "\n";
                    break;
                }
                case 2: {
                    std::string v;
                    if (!read_non_empty_string("Имя новой вершины: ", v)) {
                        return false;
                    }
                    graph.add_vertex(v);
                    std::cout << "Вершина \"" << v << "\" успешно добавлена.\n";
                    break;
                }
                case 3: {
                    std::string u;
                    std::string v;
                    if (!read_non_empty_string("Первая вершина (u): ", u) ||
                        !read_non_empty_string("Вторая вершина (v): ", v)) {
                        return false;
                    }
                    graph.add_edge(u, v);
                    std::cout << "Ребро {" << u << ", " << v << "} успешно добавлено.\n";
                    break;
                }
                case 4: {
                    std::string v;
                    if (!read_non_empty_string("Имя удаляемой вершины: ", v)) {
                        return false;
                    }
                    graph.remove_vertex(v);
                    std::cout << "Вершина \"" << v
                              << "\" и все инцидентные ей рёбра удалены.\n";
                    break;
                }
                case 5: {
                    std::string u;
                    std::string v;
                    if (!read_non_empty_string("Первая вершина ребра (u): ", u) ||
                        !read_non_empty_string("Вторая вершина ребра (v): ", v)) {
                        return false;
                    }
                    graph.remove_edge(u, v);
                    std::cout << "Ребро {" << u << ", " << v << "} удалено.\n";
                    break;
                }
                case 6: {
                    std::string u;
                    std::string v;
                    if (!read_non_empty_string("Вершина u для проверки: ", u) ||
                        !read_non_empty_string("Вершина v для проверки ребра {u, v}: ", v)) {
                        return false;
                    }
                    std::cout << "has_vertex(\"" << u << "\") = "
                              << (graph.has_vertex(u) ? "да" : "нет") << "\n";
                    std::cout << "contains_vertex(\"" << v << "\") = "
                              << (graph.contains_vertex(v) ? "да" : "нет") << "\n";
                    std::cout << "has_edge(\"" << u << "\", \"" << v << "\") = "
                              << (graph.has_edge(u, v) ? "да" : "нет") << "\n";
                    std::cout << "contains_edge(\"" << v << "\", \"" << u << "\") = "
                              << (graph.contains_edge(v, u) ? "да" : "нет") << "\n";
                    break;
                }
                case 7: {
                    std::string v;
                    if (!read_non_empty_string("Имя вершины: ", v)) {
                        return false;
                    }
                    std::cout << "Степень вершины \"" << v
                              << "\" = " << graph.vertex_degree(v) << "\n";
                    break;
                }
                case 8: {
                    std::string u;
                    std::string v;
                    if (!read_non_empty_string("Первая вершина ребра (u): ", u) ||
                        !read_non_empty_string("Вторая вершина ребра (v): ", v)) {
                        return false;
                    }
                    const std::size_t deg = graph.edge_degree(u, v);
                    std::cout << "Степень ребра {" << u << ", " << v << "} = " << deg
                              << " (deg(u) + deg(v) - 2 = "
                              << graph.vertex_degree(u) << " + "
                              << graph.vertex_degree(v) << " - 2)\n";
                    break;
                }
                case 9: {
                    if (graph.empty()) {
                        show_all_string_graph_iterators(graph, "");
                        std::cout << "\nГраф пуст — инцидентные/смежные итераторы недоступны.\n";
                    } else {
                        const std::string default_v = *graph.vertices_cbegin();
                        std::string chosen_v;
                        if (!read_line("Вершина для инцидентных рёбер и смежных вершин "
                                       "(Enter — \"" + default_v + "\"): ",
                                       chosen_v)) {
                            return false;
                        }
                        chosen_v = trim(chosen_v);
                        if (chosen_v.empty()) {
                            chosen_v = default_v;
                        }
                        show_all_string_graph_iterators(graph, chosen_v);
                    }
                    break;
                }
                case 10: {
                    std::cout << graph << "\n";
                    break;
                }
                case 11: {
                    graph.clear();
                    std::cout << "Граф очищен (empty() = "
                              << (graph.empty() ? "true" : "false") << ").\n";
                    break;
                }
                default:
                    std::cout << "Неизвестный пункт подменю.\n";
                    break;
            }
        } catch (const lab4::GraphException& ex) {
            std::cout << "[Исключение графа] " << ex.what() << "\n";
        }
    }
}

void demo_product_graph() {
    print_separator("5. Демонстрация графа UndirectedGraph<lab4::Product>");

    const lab4::Product p1(101u, "Мышь", 79.90, 30);
    const lab4::Product p2(102u, "Клавиатура", 149.99, 25);
    const lab4::Product p3(203u, "Монитор", 899.50, 10);
    const lab4::Product p4(304u, "Ноутбук", 2499.00, 4);
    const lab4::Product missing(999u, "Отсутствующий", 0.0, 0);

    lab4::UndirectedGraph<lab4::Product> g1;
    try {
        g1.add_vertex(p1);
        g1.add_vertex(p2);
        g1.add_vertex(p3);
        g1.add_vertex(p4);
        g1.add_edge(p1, p2);
        g1.add_edge(p2, p3);
        g1.add_edge(p1, p3);
        g1.add_edge(p3, p4);

        std::cout << "Исходный граф g1 (совместные покупки товаров):\n" << g1 << "\n";
        std::cout << "Степень вершины p3 (Монитор): " << g1.vertex_degree(p3) << "\n";
        std::cout << "Степень ребра {p2, p3}:       " << g1.edge_degree(p2, p3) << "\n";

        std::cout << "\nСмежные вершины для p3 (прямой и обратный обход):\n  Прямой:   ";
        for (auto it = g1.adjacent_vertices_cbegin(p3);
             it != g1.adjacent_vertices_cend(p3); ++it) {
            std::cout << *it << "  ";
        }
        std::cout << "\n  Обратный: ";
        for (auto it = g1.adjacent_vertices_crbegin(p3);
             it != g1.adjacent_vertices_crend(p3); ++it) {
            std::cout << *it << "  ";
        }
        std::cout << "\n";

        // Копирование и операторы сравнения
        lab4::UndirectedGraph<lab4::Product> g2(g1);
        std::cout << "\nСоздана глубокая копия g2(g1): (g1 == g2) = "
                  << (g1 == g2 ? "true" : "false") << "\n";

        // Удаление ребра и вершины по итератору
        auto edge_it = g2.find_edge(p1, p2);
        if (edge_it != g2.edges_end()) {
            g2.remove_edge(edge_it);
            std::cout << "В g2 удалено ребро {p1, p2} по итератору edge_iterator.\n";
        }
        auto vert_it = g2.find_vertex(p4);
        if (vert_it != g2.vertices_end()) {
            g2.erase_vertex(vert_it);
            std::cout << "В g2 удалена вершина p4 (Ноутбук) по итератору vertex_iterator.\n";
        }

        std::cout << "g1 не изменился: вершин=" << g1.vertex_count()
                  << ", рёбер=" << g1.edge_count() << "\n";
        std::cout << "g2 после изменений: вершин=" << g2.vertex_count()
                  << ", рёбер=" << g2.edge_count() << "\n";
        std::cout << "Операторы сравнения g1 и g2:\n"
                  << "  g1 == g2: " << (g1 == g2 ? "true" : "false") << "\n"
                  << "  g1 != g2: " << (g1 != g2 ? "true" : "false") << "\n"
                  << "  g1 <  g2: " << (g1 < g2 ? "true" : "false") << "\n"
                  << "  g1 <= g2: " << (g1 <= g2 ? "true" : "false") << "\n"
                  << "  g1 >  g2: " << (g1 > g2 ? "true" : "false") << "\n"
                  << "  g1 >= g2: " << (g1 >= g2 ? "true" : "false") << "\n";
    } catch (const lab4::GraphException& ex) {
        std::cout << "[Неожиданное исключение] " << ex.what() << "\n";
    }

    // Демонстрация перехвата всех 6 собственных типов исключений
    std::cout << "\n--- Демонстрация обработки исключений GraphException ---\n";

    try {
        g1.add_vertex(p1);
    } catch (const lab4::DuplicateVertexException& ex) {
        std::cout << "  [DuplicateVertexException] " << ex.what() << "\n";
    } catch (const lab4::GraphException& ex) {
        std::cout << "  [GraphException] " << ex.what() << "\n";
    }

    try {
        (void)g1.vertex_degree(missing);
    } catch (const lab4::VertexNotFoundException& ex) {
        std::cout << "  [VertexNotFoundException]  " << ex.what() << "\n";
    } catch (const lab4::GraphException& ex) {
        std::cout << "  [GraphException] " << ex.what() << "\n";
    }

    try {
        g1.add_edge(p1, p1);
    } catch (const lab4::SelfLoopException& ex) {
        std::cout << "  [SelfLoopException]        " << ex.what() << "\n";
    } catch (const lab4::GraphException& ex) {
        std::cout << "  [GraphException] " << ex.what() << "\n";
    }

    try {
        g1.add_edge(p2, p1);
    } catch (const lab4::DuplicateEdgeException& ex) {
        std::cout << "  [DuplicateEdgeException]   " << ex.what() << "\n";
    } catch (const lab4::GraphException& ex) {
        std::cout << "  [GraphException] " << ex.what() << "\n";
    }

    try {
        (void)g1.edge_degree(p1, p4);
    } catch (const lab4::EdgeNotFoundException& ex) {
        std::cout << "  [EdgeNotFoundException]    " << ex.what() << "\n";
    } catch (const lab4::GraphException& ex) {
        std::cout << "  [GraphException] " << ex.what() << "\n";
    }

    try {
        g1.remove_vertex(g1.vertices_end());
    } catch (const lab4::InvalidIteratorException& ex) {
        std::cout << "  [InvalidIteratorException] " << ex.what() << "\n";
    } catch (const lab4::GraphException& ex) {
        std::cout << "  [GraphException] " << ex.what() << "\n";
    }
}

void print_main_menu() {
    print_separator("Лабораторная работа №4 (Вариант 7) — Главное меню");
    std::cout << "  1 — Демонстрация сортировок (Shell sort и LSD Radix sort, встроенные типы)\n"
              << "  2 — Демонстрация сортировки пользовательского класса Product\n"
              << "  3 — Интерактивная сортировка пользовательского набора чисел\n"
              << "  4 — Интерактивная работа с графом UndirectedGraph<std::string>\n"
              << "  5 — Демонстрация графа UndirectedGraph<Product> и исключений\n"
              << "  0 — Выход\n";
}

}  // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    int exit_code = 0;
    try {
        lab4::UndirectedGraph<std::string> interactive_graph;
        bool running = true;

        while (running) {
            print_main_menu();
            int choice = -1;
            if (!read_int("Выберите пункт меню: ", choice)) {
                break;
            }

            switch (choice) {
                case 1:
                    demo_builtin_sorting();
                    break;
                case 2:
                    demo_product_sorting();
                    break;
                case 3:
                    if (!interactive_sorting_menu()) {
                        running = false;
                    }
                    break;
                case 4:
                    if (!interactive_string_graph_menu(interactive_graph)) {
                        running = false;
                    }
                    break;
                case 5:
                    demo_product_graph();
                    break;
                case 0:
                    std::cout << "\nЗавершение работы программы.\n";
                    running = false;
                    break;
                default:
                    std::cout << "Неизвестный пункт меню. Введите число от 0 до 5.\n";
                    break;
            }
        }
    } catch (const std::exception& ex) {
        std::cerr << "\n[Критическая ошибка] " << ex.what() << "\n";
        exit_code = 1;
    }

#ifdef _WIN32
    if (_isatty(_fileno(stdin))) {
        std::cout << "\nНажмите Enter для выхода...";
        std::cin.clear();
        std::string dummy;
        std::getline(std::cin, dummy);
    }
#endif

    return exit_code;
}
