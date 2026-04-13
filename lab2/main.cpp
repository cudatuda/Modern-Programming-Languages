/*
 * Лабораторная работа №2
 * Цель: приобретение навыков работы с матричным представлением данных;
 *       обработка матриц.
 *
 * Реализованы функции:
 *   - минимум и максимум матрицы
 *   - максимум/минимум нижне- и верхнетреугольных частей
 *   - минимум/максимум главной и второстепенной диагоналей
 *   - среднеарифметическое значений матрицы и её частей
 *   - суммы строк и столбцов
 *   - минимальные/максимальные значения строк и столбцов
 *   - суммы нижне- и верхнетреугольных частей
 *   - элемент, ближайший к среднеарифметическому
 */

#include <iostream>
#include <iomanip>
#include <cmath>
#include <climits>
#include <cfloat>
using namespace std;

const int N = 5; // размер матрицы

// Вывод матрицы на экран
void printMatrix(float m[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cout << setw(8) << setprecision(2) << fixed << m[i][j];
        cout << "\n";
    }
}

// Заполнение матрицы случайными числами (псевдослучайные значения)
void fillMatrix(float m[N][N]) {
    int seed = 42;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            seed = (seed * 1103515245 + 12345) & 0x7FFFFFFF;
            m[i][j] = (seed % 200 - 100) / 10.0f; // значения от -10.0 до 10.0
        }
}

// --- Глобальные min/max ---

float matrixMin(float m[N][N]) {
    float mn = m[0][0];
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (m[i][j] < mn) mn = m[i][j];
    return mn;
}

float matrixMax(float m[N][N]) {
    float mx = m[0][0];
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (m[i][j] > mx) mx = m[i][j];
    return mx;
}

// --- Треугольные части: нижняя (i > j), верхняя (i < j) ---

float lowerTriangleMax(float m[N][N]) {
    float mx = -FLT_MAX;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < i; j++)       // строго ниже главной диагонали
            if (m[i][j] > mx) mx = m[i][j];
    return mx;
}

float lowerTriangleMin(float m[N][N]) {
    float mn = FLT_MAX;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < i; j++)
            if (m[i][j] < mn) mn = m[i][j];
    return mn;
}

float upperTriangleMax(float m[N][N]) {
    float mx = -FLT_MAX;
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++)   // строго выше главной диагонали
            if (m[i][j] > mx) mx = m[i][j];
    return mx;
}

float upperTriangleMin(float m[N][N]) {
    float mn = FLT_MAX;
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++)
            if (m[i][j] < mn) mn = m[i][j];
    return mn;
}

// --- Диагонали ---

float mainDiagMin(float m[N][N]) {
    float mn = m[0][0];
    for (int i = 1; i < N; i++)
        if (m[i][i] < mn) mn = m[i][i];
    return mn;
}

float mainDiagMax(float m[N][N]) {
    float mx = m[0][0];
    for (int i = 1; i < N; i++)
        if (m[i][i] > mx) mx = m[i][i];
    return mx;
}

// Второстепенная диагональ: элементы m[i][N-1-i]
float antiDiagMin(float m[N][N]) {
    float mn = m[0][N-1];
    for (int i = 1; i < N; i++)
        if (m[i][N-1-i] < mn) mn = m[i][N-1-i];
    return mn;
}

float antiDiagMax(float m[N][N]) {
    float mx = m[0][N-1];
    for (int i = 1; i < N; i++)
        if (m[i][N-1-i] > mx) mx = m[i][N-1-i];
    return mx;
}

// --- Среднеарифметические значения ---

float matrixAvg(float m[N][N]) {
    float sum = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            sum += m[i][j];
    return sum / (N * N);
}

float lowerTriangleAvg(float m[N][N]) {
    float sum = 0;
    int cnt = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < i; j++) {
            sum += m[i][j];
            cnt++;
        }
    return cnt > 0 ? sum / cnt : 0;
}

float upperTriangleAvg(float m[N][N]) {
    float sum = 0;
    int cnt = 0;
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++) {
            sum += m[i][j];
            cnt++;
        }
    return cnt > 0 ? sum / cnt : 0;
}

// --- Суммы строк и столбцов ---

void rowSums(float m[N][N]) {
    cout << "Суммы строк:\n";
    for (int i = 0; i < N; i++) {
        float sum = 0;
        for (int j = 0; j < N; j++) sum += m[i][j];
        cout << "  Строка " << i << ": " << sum << "\n";
    }
}

void colSums(float m[N][N]) {
    cout << "Суммы столбцов:\n";
    for (int j = 0; j < N; j++) {
        float sum = 0;
        for (int i = 0; i < N; i++) sum += m[i][j];
        cout << "  Столбец " << j << ": " << sum << "\n";
    }
}

// --- Min/max строк и столбцов ---

void rowMinMax(float m[N][N]) {
    cout << "Min/Max строк:\n";
    for (int i = 0; i < N; i++) {
        float mn = m[i][0], mx = m[i][0];
        for (int j = 1; j < N; j++) {
            if (m[i][j] < mn) mn = m[i][j];
            if (m[i][j] > mx) mx = m[i][j];
        }
        cout << "  Строка " << i << ": min=" << mn << ", max=" << mx << "\n";
    }
}

void colMinMax(float m[N][N]) {
    cout << "Min/Max столбцов:\n";
    for (int j = 0; j < N; j++) {
        float mn = m[0][j], mx = m[0][j];
        for (int i = 1; i < N; i++) {
            if (m[i][j] < mn) mn = m[i][j];
            if (m[i][j] > mx) mx = m[i][j];
        }
        cout << "  Столбец " << j << ": min=" << mn << ", max=" << mx << "\n";
    }
}

// --- Среднеарифметические строк и столбцов ---

void rowAvg(float m[N][N]) {
    cout << "Среднее по строкам:\n";
    for (int i = 0; i < N; i++) {
        float sum = 0;
        for (int j = 0; j < N; j++) sum += m[i][j];
        cout << "  Строка " << i << ": " << sum / N << "\n";
    }
}

void colAvg(float m[N][N]) {
    cout << "Среднее по столбцам:\n";
    for (int j = 0; j < N; j++) {
        float sum = 0;
        for (int i = 0; i < N; i++) sum += m[i][j];
        cout << "  Столбец " << j << ": " << sum / N << "\n";
    }
}

// --- Суммы треугольных частей ---

float lowerTriangleSum(float m[N][N]) {
    float sum = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < i; j++)
            sum += m[i][j];
    return sum;
}

float upperTriangleSum(float m[N][N]) {
    float sum = 0;
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++)
            sum += m[i][j];
    return sum;
}

// --- Элемент, ближайший к среднеарифметическому ---

float nearestToAvg(float m[N][N]) {
    float avg = matrixAvg(m);
    float nearest = m[0][0];
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (fabs(m[i][j] - avg) < fabs(nearest - avg))
                nearest = m[i][j];
    return nearest;
}

// ============================================================
// main
// ============================================================

int main() {
    float m[N][N];
    fillMatrix(m);

    cout << "Матрица " << N << "x" << N << ":\n";
    printMatrix(m);
    cout << "\n";

    cout << fixed << setprecision(4);
    cout << "Min матрицы: "                    << matrixMin(m)       << "\n";
    cout << "Max матрицы: "                    << matrixMax(m)       << "\n";
    cout << "Max нижнетреугольной части: "     << lowerTriangleMax(m)<< "\n";
    cout << "Min нижнетреугольной части: "     << lowerTriangleMin(m)<< "\n";
    cout << "Max верхнетреугольной части: "    << upperTriangleMax(m)<< "\n";
    cout << "Min верхнетреугольной части: "    << upperTriangleMin(m)<< "\n";
    cout << "Min главной диагонали: "          << mainDiagMin(m)     << "\n";
    cout << "Max главной диагонали: "          << mainDiagMax(m)     << "\n";
    cout << "Min второстепенной диагонали: "   << antiDiagMin(m)     << "\n";
    cout << "Max второстепенной диагонали: "   << antiDiagMax(m)     << "\n";
    cout << "Среднее матрицы: "                << matrixAvg(m)       << "\n";
    cout << "Среднее нижнего треугольника: "   << lowerTriangleAvg(m)<< "\n";
    cout << "Среднее верхнего треугольника: "  << upperTriangleAvg(m)<< "\n";
    cout << "Сумма нижнего треугольника: "     << lowerTriangleSum(m)<< "\n";
    cout << "Сумма верхнего треугольника: "    << upperTriangleSum(m)<< "\n";
    cout << "Ближайший к среднему элемент: "   << nearestToAvg(m)    << "\n";
    cout << "\n";

    rowSums(m);
    cout << "\n";
    colSums(m);
    cout << "\n";
    rowMinMax(m);
    cout << "\n";
    colMinMax(m);
    cout << "\n";
    rowAvg(m);
    cout << "\n";
    colAvg(m);

    return 0;
}
