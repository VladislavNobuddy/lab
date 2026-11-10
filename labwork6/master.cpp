#include <iostream>
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    float a{ 0 }, b{ 0 }, c{ 0 }, delta{ 0 }, x1{ 0 }, x2{ 0 };

    std::cout << "Введите a, b, c. Они должны быть действительными:" << std::endl;

    std::cin >> a;
    std::cin >> b;
    std::cin >> c;

    std::cout << "Введите x1, x2, delta x, где x1 - начальная координатаx, x2 - конечная, delta x - шаг. Они должны быть действительными:" << std::endl;

    std::cin >> x1;
    std::cin >> x2;
    std::cin >> delta;

    int a_{ int(a) }, b_{ int(b) }, c_{ int(c) };

    int condition{ (a_ | b_) & (a_ | c_) };

    float result{ 0 };
    for (float start{ x1 }, end{ x2 }; start <= end; start = start + delta) {
        bool flag = false;
        if ((start < 0) && (b != 0)) {
            result = a * start * start + b;
        }
        else if ((start > 0) && (b == 0)) {
            if (start == c) {
                std::cout << start << " | " << "бесконечность" << std::endl;
                flag = true;
            }
            else {
                result = (start - a) / (start - c);
            }
        }
        else {
            if (c == 0) {
                std::cout << start << " | " << "бесконечность" << std::endl;
                flag = true;
            }
            else {
                result = start / c;
            }
        }

        if (flag == false) {
            if (condition == 0) {
                int result_ = result;
                std::cout << start << " | " << result_ << std::endl;
            }
            else {
                std::cout << start << " | " << result << std::endl;
            }
        }
    }
    return 0;

}