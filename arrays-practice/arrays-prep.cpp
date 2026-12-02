/*
================================================================================
  Подготовка к занятию: статические и динамические массивы
================================================================================

  Сборка:
    g++-15 -std=c++20 -Wall -Wextra -g -fsanitize=address,undefined arrays-prep.cpp -o prep
    ./prep

  Задачи 3, 3b, 4 и 4b — заготовки: сигнатура есть, тела нет (стоит заглушка).
  Пока заглушки на месте, их тесты в main будут писать FAIL — так и должно быть.

--------------------------------------------------------------------------------
  ЧАСТЬ 1. ТЕОРИЯ (~20 минут) — проговори вслух каждый пункт
--------------------------------------------------------------------------------
  [ ] int a[5] против new int[5]:
        где живёт (стек / куча), когда известен размер, кто освобождает.
  [ ] Почему внутри функции sizeof(a) / sizeof(a[0]) врёт?
        (массив «распадается» в указатель). Чем это заменить? std::size — где работает?
  [ ] delete против delete[]. Зачем после освобождения ptr = nullptr?
  [ ] Утечка, двойной delete[], выход за границу — что скажет ASan?
        (собери с -fsanitize=address и проверь в задачах 3/3b и 4/4b)

--------------------------------------------------------------------------------
  ЧАСТЬ 2. ЗАДАЧИ — реши сам, от простого к сложному
--------------------------------------------------------------------------------
  1. Статистика по int a[10]: сумма, минимум, максимум, среднее.
  2. reverse(int* a, std::size_t n) — разворот на месте.
  3. concat — новый массив из двух. Кто владеет результатом?
     concatCopy — то же самое через std::copy / std::copy_n.
  4. push с удвоением ёмкости. Главная задача: так устроен vector внутри.
     pushCopy — то же самое через std::copy / std::copy_n.

--------------------------------------------------------------------------------
  ЧАСТЬ 3. ЗАМЕТКИ МЕНТОРА
--------------------------------------------------------------------------------
  Типичные ловушки у новичков:
    - путают delete и delete[];
    - при расширении забывают скопировать старые данные;
    - освобождают старый буфер РАНЬШЕ, чем скопировали из него.

  Вопросы ученику:
    - «Где сейчас живёт этот массив?»
    - «Кто его удалит?»
    - «Что будет, если функция вернёт указатель на локальный int a[10]?»

  Мелочь для вывода тестов: std::cout << std::boolalpha;  -> true/false вместо 1/0.

--------------------------------------------------------------------------------
  ЧАСТЬ 4. РАЗМИНКА: повтор LC 217 (leetcode-problems/contains-duplicate.cpp)
--------------------------------------------------------------------------------
  - Сначала count(num), потом insert(num): сколько поисков в хеше на шаге?
    Что возвращает insert (там pair)? Может, он сам говорит, был ли элемент?
  - for (auto& num : nums): что даёт ссылка на int? А если бы был std::string?
  - Каких тестов не хватает, кроме «дубль рядом» и «все разные»?
  - Сложность по времени и памяти? Есть ли путь с O(1) доп. памяти и чем за него платим?
  - Что вернёт функция на пустом массиве и на массиве из одного элемента?
  - Если бы вместо vector был голый int a[n] — как изменилась бы сигнатура?

  Следующая задача на LeetCode после упражнений: LC 27 Remove Element
  (тот же «пишущий указатель», что в Move Zeroes).
================================================================================
*/

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <climits>


// ---------------------------------------------------------------------------
// Задача 1. Статистика по статическому массиву
// ---------------------------------------------------------------------------
struct Stats {
    int sum;
    int min;
    int max;
    double avg;
};

Stats calcStats(const int* a, std::size_t n) {
    // TODO: твоё решение

    // Это приём, чтобы подавить предупреждение компилятора об неиспользуемом параметре
    (void)a; (void)n;

    // Поиск минимума 
    int v_max = INT_MIN;
    int v_min = INT_MAX;
    int v_sum = 0;

    for (size_t i = 0; i < n; i++) 
    {
      int v = a[i];

      if (v > v_max) { v_max = v; }
      if (v < v_min) { v_min = v; }
      v_sum += v;
    }

    double v_avg = (double)v_sum / n;

    return {v_sum, v_min, v_max, v_avg};
}

// ---------------------------------------------------------------------------
// Задача 2. Разворот на месте
// ---------------------------------------------------------------------------
void reverse(int* a, std::size_t n) {
    // TODO: твоё решение
    int i = 0;
    while (i < n / 2)
    {
      int v_f = a[i];
      int v_l = a[n-i-1];
      a[i] = v_l;
      a[n-i-1] = v_f;
      i++;
    }
}

// ---------------------------------------------------------------------------
// Задача 3. Склейка двух массивов
//   Возвращает НОВЫЙ массив длины na + nb. Вопрос: кто его удалит?
// ---------------------------------------------------------------------------
int* concat(const int* a, std::size_t na, const int* b, std::size_t nb) {
    // TODO: твоё решение
    (void)a; (void)na; (void)b; (void)nb;
    return nullptr;
}

// ---------------------------------------------------------------------------
// Задача 3b. Та же склейка, но через std::copy / std::copy_n из <algorithm>
// ---------------------------------------------------------------------------
int* concatCopy(const int* a, std::size_t na, const int* b, std::size_t nb) {
    // TODO: твоё решение
    (void)a; (void)na; (void)b; (void)nb;
    return nullptr;
}

// ---------------------------------------------------------------------------
// Задача 4. push с удвоением ёмкости
//   data — буфер, size — сколько элементов занято, capacity — сколько выделено.
//   Если места нет — вырасти вдвое (из 0 сделай 1), скопируй, освободи старое.
//   Почему параметры переданы по ссылке?
// ---------------------------------------------------------------------------
void push(int*& data, std::size_t& size, std::size_t& capacity, int value) {
    // TODO: твоё решение
    (void)data; (void)size; (void)capacity; (void)value;
}

// ---------------------------------------------------------------------------
// Задача 4b. Тот же push, но копирование старого буфера через std::copy / std::copy_n
// ---------------------------------------------------------------------------
void pushCopy(int*& data, std::size_t& size, std::size_t& capacity, int value) {
    // TODO: твоё решение
    (void)data; (void)size; (void)capacity; (void)value;
}

// ===========================================================================
// Тесты
// ===========================================================================
static int failed = 0;

void check(bool ok, const char* name) {
    std::cout << (ok ? "  OK   " : "  FAIL ") << name << '\n';
    if (!ok) ++failed;
}

bool equal(const int* a, const int* b, std::size_t n) {
    if (a == nullptr || b == nullptr) return false;
    for (std::size_t i = 0; i < n; ++i)
        if (a[i] != b[i]) return false;
    return true;
}

int main() {
    std::cout << std::boolalpha;

    std::cout << "Задача 1: calcStats\n";
    {
        int a[10] = {5, -3, 8, 0, 12, 7, -1, 4, 9, 2};
        Stats s = calcStats(a, 10);
        check(s.sum == 43, "сумма");
        check(s.min == -3, "минимум");
        check(s.max == 12, "максимум");
        check(s.avg > 4.29 && s.avg < 4.31, "среднее");

        int one[1] = {42};
        Stats s1 = calcStats(one, 1);
        check(s1.min == 42 && s1.max == 42, "один элемент");
    }

    std::cout << "Задача 2: reverse\n";
    {
        int a[5] = {1, 2, 3, 4, 5};
        int expected[5] = {5, 4, 3, 2, 1};
        reverse(a, 5);
        check(equal(a, expected, 5), "нечётная длина");

        int b[4] = {1, 2, 3, 4};
        int expected_b[4] = {4, 3, 2, 1};
        reverse(b, 4);
        check(equal(b, expected_b, 4), "чётная длина");

        int c[1] = {7};
        reverse(c, 1);
        check(c[0] == 7, "один элемент");
    }

    std::cout << "Задача 3: concat\n";
    {
        int a[3] = {1, 2, 3};
        int b[2] = {10, 20};
        int expected[5] = {1, 2, 3, 10, 20};
        int* r = concat(a, 3, b, 2);
        check(equal(r, expected, 5), "3 + 2 элемента");
        delete[] r;  // владелец результата — вызывающий код

        int* r2 = concat(a, 3, nullptr, 0);
        check(equal(r2, a, 3), "второй массив пустой");
        delete[] r2;
    }

    std::cout << "Задача 3b: concatCopy\n";
    {
        int a[3] = {1, 2, 3};
        int b[2] = {10, 20};
        int expected[5] = {1, 2, 3, 10, 20};
        int* r = concatCopy(a, 3, b, 2);
        check(equal(r, expected, 5), "3 + 2 элемента");
        delete[] r;  // владелец результата — вызывающий код

        int* r2 = concatCopy(a, 3, nullptr, 0);
        check(equal(r2, a, 3), "второй массив пустой");
        delete[] r2;
    }

    std::cout << "Задача 4: push\n";
    {
        int* data = nullptr;
        std::size_t size = 0;
        std::size_t capacity = 0;

        push(data, size, capacity, 1);
        check(size == 1 && capacity == 1, "первый push: 0 -> 1");

        push(data, size, capacity, 2);
        check(size == 2 && capacity == 2, "второй push: 1 -> 2");

        push(data, size, capacity, 3);
        check(size == 3 && capacity == 4, "третий push: 2 -> 4");

        for (int v = 4; v <= 10; ++v) push(data, size, capacity, v);
        int expected[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
        check(size == 10 && capacity == 16, "10 элементов, ёмкость 16");
        check(equal(data, expected, 10), "данные сохранились при росте");

        delete[] data;
        data = nullptr;
    }

    std::cout << "Задача 4b: pushCopy\n";
    {
        int* data = nullptr;
        std::size_t size = 0;
        std::size_t capacity = 0;

        pushCopy(data, size, capacity, 1);
        check(size == 1 && capacity == 1, "первый push: 0 -> 1");

        pushCopy(data, size, capacity, 2);
        check(size == 2 && capacity == 2, "второй push: 1 -> 2");

        pushCopy(data, size, capacity, 3);
        check(size == 3 && capacity == 4, "третий push: 2 -> 4");

        for (int v = 4; v <= 10; ++v) pushCopy(data, size, capacity, v);
        int expected[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
        check(size == 10 && capacity == 16, "10 элементов, ёмкость 16");
        check(equal(data, expected, 10), "данные сохранились при росте");

        delete[] data;
        data = nullptr;
    }

    std::cout << (failed == 0 ? "\nВсё прошло!\n" : "\nЕсть FAIL, работаем дальше.\n");
    return 0;
}
