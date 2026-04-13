/*
 * Лабораторная работа №4
 * Цель: приобретение навыков обработки строковых данных.
 *
 * Реализованы собственные варианты стандартных строковых функций:
 *   - dlina1/2/3  — определение длины строки тремя способами
 *   - myCopy      — копирование строки
 *   - myCmp       — сравнение строк
 *   - myConcat    — конкатенация строк
 *
 * Дополнительно:
 *   - работа с массивом строк
 *   - версии функций с динамической памятью (malloc/calloc)
 */

#include <iostream>
#include <cstring>   // для демонстрации стандартных функций
#include <cstdlib>   // malloc, calloc, free
using namespace std;

// ============================================================
// Задание 1: знакомство со стандартными строковыми функциями
// ============================================================

void task1_stdlib() {
    cout << "--- Задание 1: стандартные строковые функции ---\n";

    char str1[] = "qwerty";
    char str2[] = "1234567890";
    char buf[50];

    cout << "strlen(str1) = " << strlen(str1) << "\n";
    cout << "strlen(str2) = " << strlen(str2) << "\n";

    strcpy(buf, str1);
    cout << "strcpy(buf, str1): buf = \"" << buf << "\"\n";

    strcat(buf, str2);
    cout << "strcat(buf, str2): buf = \"" << buf << "\"\n";

    int cmp = strcmp(str1, str2);
    cout << "strcmp(\"" << str1 << "\", \"" << str2 << "\") = " << cmp
         << (cmp < 0 ? "  (str1 < str2)" : cmp > 0 ? "  (str1 > str2)" : "  (равны)")
         << "\n";
}

// ============================================================
// Задание 2: собственные реализации строковых функций
// ============================================================

// Способ 1: через счётчик с индексом
int dlina1(const char* s) {
    int cnt = 0;
    while (s[cnt] != '\0') cnt++;
    return cnt;
}

// Способ 2: через указатель
int dlina2(const char* s) {
    const char* p = s;
    while (*p) p++;          // двигаем указатель до нуль-терминатора
    return (int)(p - s);     // разность указателей = длина
}

// Способ 3: рекурсия
int dlina3(const char* s) {
    if (*s == '\0') return 0;
    return 1 + dlina3(s + 1);
}

// Копирование строки src -> dst
void myCopy(char* dst, const char* src) {
    while ((*dst++ = *src++) != '\0'); // копируем символ за символом, включая '\0'
}

// Сравнение строк: возвращает 0 если равны, <0 если s1<s2, >0 если s1>s2
int myCmp(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++; s2++;
    }
    return (unsigned char)*s1 - (unsigned char)*s2;
}

// Конкатенация: дописываем src в конец dst (dst должен иметь достаточно места)
void myConcat(char* dst, const char* src) {
    while (*dst) dst++;        // переходим к концу dst
    while ((*dst++ = *src++) != '\0'); // дописываем src
}

void task2_own_functions() {
    cout << "\n--- Задание 2: собственные реализации ---\n";

    char str1[] = "qwerty";
    char str2[] = "1234567890";

    cout << "dlina1(\"" << str1 << "\") = " << dlina1(str1) << "\n";
    cout << "dlina2(\"" << str1 << "\") = " << dlina2(str1) << "\n";
    cout << "dlina3(\"" << str1 << "\") = " << dlina3(str1) << "\n";

    char buf[50];
    myCopy(buf, str1);
    cout << "myCopy -> buf = \"" << buf << "\"\n";

    int cmp = myCmp(str1, str2);
    cout << "myCmp(\"" << str1 << "\", \"" << str2 << "\") = " << cmp << "\n";

    myConcat(buf, str2);
    cout << "myConcat -> buf = \"" << buf << "\"\n";
}

// ============================================================
// Задание 3: функции с динамической памятью (malloc)
// ============================================================

// Копирование с выделением памяти через malloc
char* myCopyDynamic(const char* src) {
    int len = dlina1(src);
    char* dst = (char*)malloc((len + 1) * sizeof(char)); // +1 для '\0'
    if (!dst) { cerr << "Ошибка выделения памяти\n"; return nullptr; }
    myCopy(dst, src);
    return dst;
}

// Конкатенация с выделением памяти через calloc (обнуляет память)
char* myConcatDynamic(const char* s1, const char* s2) {
    int len = dlina1(s1) + dlina1(s2);
    char* result = (char*)calloc(len + 1, sizeof(char)); // calloc гарантирует нули
    if (!result) { cerr << "Ошибка выделения памяти\n"; return nullptr; }
    myCopy(result, s1);
    myConcat(result, s2);
    return result;
}

void task3_dynamic_memory() {
    cout << "\n--- Задание 3: динамическая память ---\n";

    const char* original = "Hello";
    const char* suffix   = ", World!";

    char* copy = myCopyDynamic(original);
    cout << "myCopyDynamic(\"" << original << "\") = \"" << copy << "\"\n";

    char* joined = myConcatDynamic(original, suffix);
    cout << "myConcatDynamic = \"" << joined << "\"\n";

    // Освобождаем память после использования
    free(copy);
    free(joined);

    // Демонстрация calloc vs malloc:
    // malloc — выделяет блок памяти без инициализации (содержимое непредсказуемо)
    // calloc — выделяет блок И заполняет его нулями
    cout << "\ncalloc vs malloc:\n";
    char* m = (char*)malloc(5);
    char* c = (char*)calloc(5, 1);
    // c[0..4] гарантированно == '\0', содержимое m непредсказуемо
    c[0] = 'O'; c[1] = 'K'; // используем только заданные символы
    cout << "  calloc буфер после записи: \"" << c << "\"\n";
    free(m);
    free(c);
}

// ============================================================
// Задание 5: массив строк
// ============================================================

void task5_string_array() {
    cout << "\n--- Задание 5: массив строк ---\n";

    // Массив указателей на строки
    const char* words[] = {"apple", "banana", "cherry", "date", "elderberry"};
    int count = 5;

    cout << "Массив строк:\n";
    for (int i = 0; i < count; i++)
        cout << "  [" << i << "] " << words[i]
             << "  (длина: " << dlina2(words[i]) << ")\n";

    // Поиск самой длинной строки
    int maxLen = 0, maxIdx = 0;
    for (int i = 0; i < count; i++) {
        int len = dlina1(words[i]);
        if (len > maxLen) { maxLen = len; maxIdx = i; }
    }
    cout << "Самая длинная строка: \"" << words[maxIdx] << "\" (длина " << maxLen << ")\n";

    // Сортировка массива строк по алфавиту (пузырёк + myCmp)
    // Создаём копии для сортировки (динамически)
    char* sortable[5];
    for (int i = 0; i < count; i++) {
        sortable[i] = (char*)malloc(dlina1(words[i]) + 1);
        myCopy(sortable[i], words[i]);
    }

    for (int i = 0; i < count - 1; i++)
        for (int j = 0; j < count - 1 - i; j++)
            if (myCmp(sortable[j], sortable[j + 1]) > 0) {
                char* t = sortable[j];
                sortable[j] = sortable[j + 1];
                sortable[j + 1] = t;
            }

    cout << "После сортировки:\n";
    for (int i = 0; i < count; i++) {
        cout << "  [" << i << "] " << sortable[i] << "\n";
        free(sortable[i]);
    }
}

// ============================================================
// main
// ============================================================

int main() {
    task1_stdlib();
    task2_own_functions();
    task3_dynamic_memory();
    task5_string_array();
    return 0;
}
