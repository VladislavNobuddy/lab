#include <iostream>
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    using namespace std;

    // const int MAX_SIZE = 100;

    //int temp_n1{ 1 };
    //int temp_m1{ 1 };
    //int temp_n2{ 1 };
    //int temp_m2{ 1 };

    //for (int i{ 0 }, j{ 0 }; i < 4; i++, j++) {
    //    std::cout << ((i % 2 == 0) ? ("Введите n (количество строк) для матрицы ") : ("Введите (количество столбцов) m для матрицы ")) << ((j < 2) ? ("1:") : ("2:")) << std::endl;
    //    
    //    switch (j < 2) {
    //        case true:
    //            switch (i % 2) {

    //                case 0:
    //                    std::cin >> temp_n1;
    //                    break;

    //                case 1:
    //                    std::cin >> temp_m1;
    //                    break;
    //            }
    //            break;

    //        case false:
    //            switch (i % 2) {

    //                case 0:
    //                    std::cin >> temp_n2;
    //                    break;

    //                case 1:
    //                    std::cin >> temp_m2;
    //                    break;
    //            }
    //            break;
    //    }  
    //}

    //const int first_n{ temp_n1 };
    //const int first_m{ temp_m1 };
    //const int second_n{ temp_n2 };
    //const int second_m{ temp_m2 };

    const int first_n = 2;
    const int first_m = 3;
    const int second_n = 3;
    const int second_m = 2;

    int A[first_n][first_m];
    int B[second_n][second_m];
    int C[first_n][second_m];

    if (first_m != second_n) {
        std::cout << "ERROR 1: Количество столбцов 1 не совпадает с количеством строчек 2. Операция невозможна";
        return 1;
    }

    // Ввод первой матрицы
    cout << "Введите элементы матрицы A (" << first_n << "x" << first_m << "):" << endl;
    for (int i = 0; i < first_n; ++i) {
        for (int j = 0; j < first_m; ++j) {
            cin >> A[i][j];
        }
    }

    // Ввод второй матрицы
    cout << "Введите элементы матрицы B (" << second_n << "x" << second_m << "):" << endl;
    for (int i = 0; i < second_n; ++i) {
        for (int j = 0; j < second_m; ++j) {
            cin >> B[i][j];
        }
    }

    // Перемножение матриц
    for (int i = 0; i < first_n; ++i) {
        for (int j = 0; j < second_m; ++j) {
            C[i][j] = 0;
            for (int k = 0; k < first_m; ++k) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    // Вывод результата
    cout << "Результат умножения (" << first_n << "x" << second_m << "):" << endl;
    for (int i = 0; i < first_n; ++i) {
        for (int j = 0; j < second_m; ++j) {
            cout << C[i][j] << "\t";
        }
        cout << endl;
    }

    return 0;
}