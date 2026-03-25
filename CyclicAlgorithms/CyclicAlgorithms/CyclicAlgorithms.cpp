#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#include <numeric>


// Объявления функций
void minNumberDoesNotExist(int n);

void createArray(std::vector<int>& A);
void printArray(const std::vector<int>& A);
void reverseArray(std::vector<int>& A);

void enterArray(std::vector<int>& B, int n);
bool arrayCheck(const std::vector<int>& B, int n);

int countEqual(const std::vector<int>& a, const std::vector<int>& b);

void swapParts(std::vector<int>& A, int n);

std::vector<std::vector<int>> multiply(const std::vector<std::vector<int>>& A, const std::vector<std::vector<int>>& B);
void createMatrix(std::vector<std::vector<int>>& A);
void printMatrix(const std::vector<std::vector<int>>& A);

void fareyFractions(int n);

void countSets();

// main
int main()
{
    setlocale(LC_ALL, "rus");
    srand(static_cast<unsigned>(time(nullptr)));

    int n;

    std::cout << "================ ЗАДАЧА 1 ================\n";
    std::cout << "Дано число n. Найти наименьшую цифру, которая отсутствует в его десятичной записи.\n";
    std::cout << "Введите n: ";
    std::cin >> n;
    minNumberDoesNotExist(n);

    std::cout << "\n\n================ ЗАДАЧА 2 ================\n";
    std::cout << "Переставить элементы массива в обратном порядке.\n";
    std::cout << "Введите размер массива: ";
    std::cin >> n;
    std::vector<int> A(n);
    createArray(A);
    std::cout << "Исходный массив:\n";
    printArray(A);
    reverseArray(A);
    std::cout << "Массив после разворота:\n";
    printArray(A);

    std::cout << "\n\n================ ЗАДАЧА 3 ================\n";
    std::cout << "Проверить, является ли массив перестановкой чисел от 1 до n.\n";
    std::cout << "Введите n: ";
    std::cin >> n;
    std::vector<int> B(n);
    std::cout << "Введите " << n << " элементов массива:\n";
    enterArray(B, n);
    std::cout << "Введённый массив:\n";
    printArray(B);
    if (arrayCheck(B, n)) {
        std::cout << "Результат: массив ЯВЛЯЕТСЯ перестановкой чисел от 1 до " << n << ".\n";
    }
    else {
        std::cout << "Результат: массив НЕ является перестановкой чисел от 1 до " << n << ".\n";
    }

    std::cout << "\n================ ЗАДАЧА 4 ================\n";
    std::cout << "Даны два возрастающих массива. Найти количество общих элементов.\n";
    std::cout << "(массивы генерируются случайно, сортируем их).\n";

    std::cout << "Введите размер первого массива: ";
    std::cin >> n;
    std::vector<int> M(n);
    createArray(M);
    sort(M.begin(), M.end());

    int size2;
    std::cout << "Введите размер второго массива: ";
    std::cin >> size2;
    std::vector<int> N(size2);
    createArray(N);
    sort(N.begin(), N.end());

    std::cout << "Первый отсортированный массив:\n";
    printArray(M);
    std::cout << "Второй отсортированный массив:\n";
    printArray(N);

    int commonCount = countEqual(M, N);
    std::cout << "Количество общих элементов: " << commonCount << '\n';

    std::cout << "\n================ ЗАДАЧА 5 ================\n";
    std::cout << "Дан массив из n + m элементов.\n";
    std::cout << "Поменять местами начало длины n и конец длины m без вспомогательных массивов.\n";
    std::cout << "Введите размер массива: ";
    std::cin >> n;
    std::vector<int> X(n);
    createArray(X);
    std::cout << "Исходный массив:\n";
    printArray(X);

    int firstPart;
    std::cout << "Введите размер первой части: ";
    std::cin >> firstPart;

    if (firstPart < 0 || firstPart > static_cast<int>(X.size())) {
        std::cout << "Ошибка: размер первой части задан неверно.\n";
    }
    else {
        swapParts(X, firstPart);
        std::cout << "Массив после перестановки частей:\n";
        printArray(X);
    }

    std::cout << "\n================ ЗАДАЧА 6 ================\n";
    std::cout << "Даны две матрицы размера n x k и k x m.\n";
    std::cout << "Найти их произведение.\n";

    int k, m;
    std::cout << "Введите n, k, m: ";
    std::cin >> n >> k >> m;

    std::vector<std::vector<int>> AA(n, std::vector<int>(k));
    std::vector<std::vector<int>> BB(k, std::vector<int>(m));

    createMatrix(AA);
    createMatrix(BB);

    std::cout << "Матрица A (" << n << " x " << k << "):\n";
    printMatrix(AA);

    std::cout << "Матрица B (" << k << " x " << m << "):\n";
    printMatrix(BB);

    std::vector<std::vector<int>> C = multiply(AA, BB);
    std::cout << "Произведение A * B:\n";
    printMatrix(C);

    std::cout << "\n================ ЗАДАЧА 7 ================\n";
    std::cout << "Последовательность Фарея.\n";
    std::cout << "Напечатать все простые несократимые дроби между 0 и 1,\n";
    std::cout << "знаменатели которых меньше заданного числа n.\n";
    std::cout << "Введите n: ";
    std::cin >> n;
    fareyFractions(n);

    std::cout << "\n================ ЗАДАЧА 8 ================\n";
    std::cout << "Дано целое число k, а также k наборов ненулевых целых чисел.\n";
    std::cout << "Признак окончания каждого набора — число 0.\n";
    std::cout << "Для каждого набора вывести количество элементов,\n";
    std::cout << "а также общее количество элементов во всех наборах.\n";
    countSets();

    return 0;
}

// Реализации функций

void minNumberDoesNotExist(int n)
{
    std::vector<int> digits(10, 0);
    n = abs(n);

    if (n == 0) {
        digits[0] = 1;
    }

    while (n > 0) {
        digits[n % 10]++;
        n /= 10;
    }

    for (int i = 0; i < 10; i++) {
        if (digits[i] == 0) {
            std::cout << "Наименьшая отсутствующая цифра: " << i << '\n';
            return;
        }
    }

    std::cout << "В записи числа присутствуют все цифры от 0 до 9.\n";
}

void createArray(std::vector<int>& A)
{
    for (int& x : A) {
        x = -10 + rand() % 21;
    }
}

void printArray(const std::vector<int>& A)
{
    for (int x : A) {
        std::cout << x << '\t';
    }
    std::cout << '\n';
}

void reverseArray(std::vector<int>& A)
{
    int i = 0;
    int j = static_cast<int>(A.size()) - 1;

    while (i < j) {
        std::swap(A[i], A[j]);
        i++;
        j--;
    }
}

void enterArray(std::vector<int>& B, int n)
{
    for (int i = 0; i < n; i++) {
        std::cin >> B[i];
    }
}

bool arrayCheck(const std::vector<int>& B, int n)
{
    std::vector<int> used(n + 1, 0);

    for (int i = 0; i < n; i++) {
        if (B[i] < 1 || B[i] > n) {
            return false;
        }
        if (used[B[i]] != 0) {
            return false;
        }
        used[B[i]] = 1;
    }

    return true;
}

int countEqual(const std::vector<int>& a, const std::vector<int>& b)
{
    int i = 0;
    int j = 0;
    int count = 0;
    int x = static_cast<int>(a.size());
    int y = static_cast<int>(b.size());

    while (i < x && j < y) {
        if (a[i] == b[j]) {
            count++;
            i++;
            j++;
        }
        else if (a[i] < b[j]) {
            i++;
        }
        else {
            j++;
        }
    }

    return count;
}

void swapParts(std::vector<int>& A, int n)
{
    reverse(A.begin(), A.begin() + n);
    reverse(A.begin() + n, A.end());
    reverse(A.begin(), A.end());
}

std::vector<std::vector<int>> multiply(const std::vector<std::vector<int>>& A, const std::vector<std::vector<int>>& B)
{
    int n = static_cast<int>(A.size());
    int k = static_cast<int>(A[0].size());
    int m = static_cast<int>(B[0].size());

    std::vector<std::vector<int>> C(n, std::vector<int>(m, 0));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            for (int p = 0; p < k; p++) {
                C[i][j] += A[i][p] * B[p][j];
            }
        }
    }

    return C;
}

void createMatrix(std::vector<std::vector<int>>& A)
{
    for (auto& row : A) {
        for (int& x : row) {
            x = -10 + rand() % 21;
        }
    }
}

void printMatrix(const std::vector<std::vector<int>>& A)
{
    for (const auto& row : A) {
        for (int x : row) {
            std::cout << x << '\t';
        }
        std::cout << '\n';
    }
}

void fareyFractions(int n)
{
    if (n <= 1) {
        std::cout << "Для n <= 1 подходящих дробей нет.\n";
        return;
    }

    std::cout << "Простые несократимые дроби между 0 и 1,\nу которых знаменатель меньше " << n << ":\n";

    bool found = false;

    for (int denominator = 2; denominator < n; denominator++) {
        for (int numerator = 1; numerator < denominator; numerator++) {
            if (std::gcd(numerator, denominator) == 1) {
                std::cout << numerator << '/' << denominator << '\n';
                found = true;
            }
        }
    }

    if (!found) {
        std::cout << "Таких дробей нет.\n";
    }
}

void countSets()
{
    int k;
    std::cout << "Введите количество наборов k: ";
    std::cin >> k;

    int totalCount = 0;

    for (int i = 1; i <= k; i++) {
        std::cout << "Введите элементы набора #" << i
            << " (завершите набор числом 0):\n";

        int count = 0;
        int x;
        std::cin >> x;

        while (x != 0) {
            count++;
            totalCount++;
            std::cin >> x;
        }

        std::cout << "Количество элементов в наборе #" << i << ": " << count << '\n';
    }

    std::cout << "Общее количество элементов во всех наборах: " << totalCount << '\n';
}