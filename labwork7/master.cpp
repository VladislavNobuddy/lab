#include <iostream>
#include <iomanip>
#include <windows.h>

using namespace std;

const int MAX_SIZE = 10; // максимальный размер матриц

// ввод элементов матрицы 
void readMatrix(int X[][MAX_SIZE], int rows, int columns, char name) {
    cout << "Введите элементы матрицы " << name << " (" << rows << "x" << columns << "):" << endl;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) { //при вводе пользователем, после пробела начинается следующая итерация j
            cin >> X[i][j];
        }
    }
}

// умножение матриц: C = A * B
// A имеет размер an x am, B имеет размер bn x bm, C получает размер an x bm.
void multiply(const int A[MAX_SIZE][MAX_SIZE], int an, int am,
    const int B[MAX_SIZE][MAX_SIZE], int bm, //am = bn, поэтому мы не задаем здесь данную переменную
    int C[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < an; ++i) { // перебор по строкам (их всего an)
        for (int j = 0; j < bm; ++j) { //перебор по столбцам (их всего bm)
            C[i][j] = 0; //необходимая очистка, т.к. ниже мы прибавляем к текущему значению 

            for (int k = 0; k < am; ++k) { //проход по столбцам A и строкам B
                C[i][j] += A[i][k] * B[k][j]; 
            }
        }
    }
}

// Вывод матрицы с выравниванием по ширине 6 символов
void printMatrix(const int X[MAX_SIZE][MAX_SIZE], int rows, int columns) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            cout << setw(6) << X[i][j]; //для каждого числа задаем 6 клеток пространства в целях выравнивания
        }
        cout << endl;
    }
}

// Копирование матрицы rows x cols из src в dst
void copyMatrix(const int src[][MAX_SIZE], int rows, int cols, int dst[][MAX_SIZE]) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            dst[i][j] = src[i][j];
        }
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // Константы размерностей для 7.1
    const int first_n = 2;
    const int first_m = 3;
    const int second_n = 3;
    const int second_m = 2;

    if (first_m != second_n) { // Выше размерности задаются константами, однако эта проверка была написана заранее для возможности последующего добавления ввода размерностей с клавиатуры для 8 задания, ведь для выполнения умножения матриц необходимо учесть соответствующее условие
        cout << "ERROR 1: Количество столбцов 1 не совпадает с количеством строк 2. Операция невозможна" << endl;
        return 1;
    }

    int A[MAX_SIZE][MAX_SIZE];
    int B[MAX_SIZE][MAX_SIZE];
    int C[MAX_SIZE][MAX_SIZE];

    readMatrix(A, first_n, first_m, 'A');
    readMatrix(B, second_n, second_m, 'B');

    multiply(A, first_n, first_m, B, second_m, C);

    cout << "Результат умножения (" << first_n << "x" << second_m << "):" << endl;
    printMatrix(C, first_n, second_m);

    //Возведение квадратной матрицы в степень. Именно квадратной, т.к. возведение в степень прямоугольной матрицы - невозможно

    int n{0}; // размер квадратной матрицы

    cout << "Введите размерность для квадратной матрицы (целое число >= 1)";
    cin >> n;

    int M[MAX_SIZE][MAX_SIZE]; // квадратная матрица
    int R[MAX_SIZE][MAX_SIZE]; // результат
    int T[MAX_SIZE][MAX_SIZE]; // временная матрица

    readMatrix(M, n, n, 'M');

    int power{0};
    
    cout << "Введите натуральную степень (целое число >= 1): ";
    cin >> power;
    
    copyMatrix(M, n, n, R);

    // Умножаем R необходимое количество раз само на себя
    for (int i = 2; i <= power; i++) {
        multiply(R, n, n, M, n, T); // T = R * M
        copyMatrix(T, n, n, R); // R = T
    }

    cout << "Матрица в степени " << power << ":" << endl;
    printMatrix(R, n, n);

    return 0;
}
