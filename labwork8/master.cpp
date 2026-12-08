#include <iostream>
#include <iomanip>
#include <windows.h>

using namespace std;

// линейный индекс элемента (i, j) в матрице с columns столбцами (хранение по строкам)
int index(int i, int j, int columns) {
    return i * columns + j; //матрица записана в строчку, поэтому, чтобы попасть в определенный элемент, необходимо пройтись по количеству элементов в одной строке, * количество столбцов и прибавить к индексу элемента в строчке
}

// ввод элементов матрицы
void readMatrix(int* X, int rows, int columns, char name) {
    cout << "Введите элементы матрицы " << name << " (" << rows << "x" << columns << "):" << endl;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) { // после пробелов начинается следующая итерация
            cin >> X[index(i, j, columns)];
        }
    }
}

// умножение матриц: C = A * B
// A имеет размер an x am, B имеет размер am x bm, C получает размер an x bm
void multiply(int* A, int an, int am, int* B, int bm, int* C) { //ссылаемся на указатели, чтобы компилятор не копировал каждый раз матрицу, а знал, куда именно обращаться
    for (int i = 0; i < an; ++i) {
        for (int j = 0; j < bm; ++j) {
            C[index(i, j, bm)] = 0;
            for (int k = 0; k < am; ++k) {
                C[index(i, j, bm)] += A[index(i, k, am)] * B[index(k, j, bm)];
            }
        }
    }
}

// вывод матрицы с выравниванием по ширине 6 символов
void printMatrix(int* X, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            cout << setw(6) << X[index(i, j, cols)];
        }
        cout << endl;
    }
}

// копирование матрицы rows x cols из src в dst
void copyMatrix(int* source, int rows, int columns, int* destination) {
    for (int i = 0; i < rows * columns; ++i) {
        destination[i] = source[i];
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << "Введите количество строк матрицы A: ";
    int an{ 2 };
    cin >> an;
    
    cout << "Введите количество столбцов матрицы A (Оно будет равно количеству строк матрицы B): ";
    int am{ 2 };
    cin >> am;

    int bn{am}; //количество строк для второй матрицы автоматически подставляется, потому что иначе все дальнейшие операции невозможны. вводить другое число кроме как равно am бессмысленно

    cout << "Введите количество столбцов матрицы B: ";
    int bm{ 2 };
    cin >> bm;

    int* A = new int[an * am]; //используем указатели, т.к. по ТЗ необходимо использование динамических массивов, иначе не обойтись
    int* B = new int[bn * bm];
    int* C = new int[an * bm];

    readMatrix(A, an, am, 'A');
    readMatrix(B, bn, bm, 'B');

    multiply(A, an, am, B, bm, C);

    cout << "Результат умножения (" << an << "x" << bm << "):" << endl;
    printMatrix(C, an, bm);

    delete[] A; //удаляем
    delete[] B;
    delete[] C;

    cout << "" << endl;
    cout << "Возведение квадратной матрицы в степень" << endl;

    cout << "Введите размерность квадратной матрицы n: ";
    int n{ 2 };
    cin >> n;

    cout << "Введите натуральную степень: ";
    int power{ 2 };
    cin >> power;

    int* M = new int[n * n];  // исходная матрица
    int* R = new int[n * n];  // результат
    int* T = new int[n * n];  // временная матрица

    readMatrix(M, n, n, 'M');

    // R = M^1    
    copyMatrix(M, n, n, R);

    // R = R * M, получается M^power
    for (int p = 2; p <= power; ++p) {
        multiply(R, n, n, M, n, T);
        copyMatrix(T, n, n, R);
    }

    cout << "Матрица в степени " << power << ":" << endl;
    printMatrix(R, n, n);

    delete[] M;
    delete[] R;
    delete[] T;

    return 0;
}
