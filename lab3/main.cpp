/*
 * Лабораторная работа №3
 * Цель: освоение основных методов упорядочения числовых данных;
 *       знакомство с реализацией различных алгоритмов сортировки средствами C++.
 *
 * Реализованы:
 *   1. Сортировка методом «мини-макса» (выбором)
 *   2. Сортировка методом пузырька
 *   3. Быстрая сортировка (QuickSort)
 *   4. Сортировка чётных по возрастанию, нечётных по убыванию
 *   5. Сортировка на интервале индексов [N1..N2] по возрастанию и убыванию
 */

#include <iostream>
using namespace std;

const int SIZE = 12;

// Вспомогательная функция вывода массива
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << "\n";
}

// Копирование массива src -> dst
void copyArray(int src[], int dst[], int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
}

// ============================================================
// 1. Сортировка методом «мини-макса» (сортировка выбором)
//    На каждом шаге ищем минимум в неотсортированной части
//    и ставим его на нужное место.
// ============================================================
void sortMinMax(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int imin = i; // индекс текущего минимума
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[imin]) imin = j;
        // меняем местами найденный минимум и текущую позицию
        int t = arr[i];
        arr[i] = arr[imin];
        arr[imin] = t;
    }
}

// ============================================================
// 2. Сортировка пузырьком
//    Проходим по массиву, «всплывая» большие элементы вправо.
//    Флаг swapped позволяет досрочно прервать, если массив уже
//    упорядочен.
// ============================================================
void sortBubble(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
                swapped = true;
            }
        }
        if (!swapped) break; // массив уже отсортирован
    }
}

// ============================================================
// 3. Быстрая сортировка (QuickSort)
//    Разбиваем массив вокруг опорного элемента (pivot = средний),
//    рекурсивно сортируем обе части.
// ============================================================
void sortQuick(int arr[], int left, int right) {
    if (left >= right) return;

    int pivot = arr[(left + right) / 2]; // опорный элемент
    int i = left, j = right;

    while (i <= j) {
        while (arr[i] < pivot) i++;
        while (arr[j] > pivot) j--;
        if (i <= j) {
            int t = arr[i];
            arr[i] = arr[j];
            arr[j] = t;
            i++; j--;
        }
    }
    // рекурсивные вызовы для левой и правой частей
    sortQuick(arr, left, j);
    sortQuick(arr, i, right);
}

// ============================================================
// 4. Сортировка чётных по возрастанию, нечётных по убыванию
//    Раздельно собираем чётные и нечётные, сортируем их,
//    затем расставляем обратно на исходные позиции.
// ============================================================
void sortEvenAscOddDesc(int arr[], int n) {
    // собираем чётные и нечётные в отдельные буферы
    int evens[SIZE], odds[SIZE];
    int eCnt = 0, oCnt = 0;

    for (int i = 0; i < n; i++) {
        if (arr[i] % 2 == 0) evens[eCnt++] = arr[i];
        else                  odds[oCnt++]  = arr[i];
    }

    // чётные — по возрастанию (пузырёк)
    sortBubble(evens, eCnt);

    // нечётные — по убыванию (пузырёк + разворот)
    sortBubble(odds, oCnt);
    for (int i = 0, j = oCnt - 1; i < j; i++, j--) {
        int t = odds[i]; odds[i] = odds[j]; odds[j] = t;
    }

    // расставляем обратно
    int eIdx = 0, oIdx = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] % 2 == 0) arr[i] = evens[eIdx++];
        else                  arr[i] = odds[oIdx++];
    }
}

// ============================================================
// 5. Сортировка на интервале индексов [n1..n2]
//    Только элементы в диапазоне индексов подлежат сортировке.
// ============================================================
void sortRange(int arr[], int n1, int n2, bool ascending) {
    // используем сортировку пузырьком на подмассиве
    for (int i = n1; i < n2; i++) {
        for (int j = n1; j < n2 - (i - n1); j++) {
            bool needSwap = ascending ? (arr[j] > arr[j + 1])
                                       : (arr[j] < arr[j + 1]);
            if (needSwap) {
                int t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
            }
        }
    }
}

// ============================================================
// main
// ============================================================

int main() {
    int original[SIZE] = {2, 5, -8, 1, -4, 6, 3, -5, -9, 13, 0, 4};
    int arr[SIZE];

    cout << "Исходный массив:\n";
    printArray(original, SIZE);

    // 1. Метод мини-макса
    copyArray(original, arr, SIZE);
    sortMinMax(arr, SIZE);
    cout << "\n1. Сортировка выбором (мини-макс):\n";
    printArray(arr, SIZE);

    // 2. Пузырёк
    copyArray(original, arr, SIZE);
    sortBubble(arr, SIZE);
    cout << "\n2. Сортировка пузырьком:\n";
    printArray(arr, SIZE);

    // 3. Быстрая сортировка
    copyArray(original, arr, SIZE);
    sortQuick(arr, 0, SIZE - 1);
    cout << "\n3. Быстрая сортировка:\n";
    printArray(arr, SIZE);

    // 4. Чётные по возрастанию, нечётные по убыванию
    copyArray(original, arr, SIZE);
    sortEvenAscOddDesc(arr, SIZE);
    cout << "\n4. Чётные по возрастанию, нечётные по убыванию:\n";
    printArray(arr, SIZE);

    // 5. Сортировка на интервале [2..7] по возрастанию
    copyArray(original, arr, SIZE);
    sortRange(arr, 2, 7, true);
    cout << "\n5a. Сортировка на индексах [2..7] по возрастанию:\n";
    printArray(arr, SIZE);

    // 5. Сортировка на интервале [2..7] по убыванию
    copyArray(original, arr, SIZE);
    sortRange(arr, 2, 7, false);
    cout << "\n5b. Сортировка на индексах [2..7] по убыванию:\n";
    printArray(arr, SIZE);

    return 0;
}
