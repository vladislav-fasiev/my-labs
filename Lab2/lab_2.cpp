#include <iostream>
#include <cmath>
#include <iomanip>

// Функция из первого задания
double f(double x) {
    return x - std::cos(x);
}

// Точное значение Y(x) из второго задания
double func_y(double x) {
    return (std::exp(x) + std::exp(-x)) / 2.0;
}

// Сумма ряда S(x) из второго задания
double func_s(double x, double e, int &n) {
    double s = 1.0;
    double t = 1.0;
    n = 0;

    while (true) {
        n++;
        double k = (x * x) / ((2.0 * n - 1.0) * (2.0 * n));
        t = t * k;

        if (std::abs(t) < e) {
            n--;
            break;
        }
        s += t;
    }
    return s;
}

// Первое задание: метод половинного деления
void task1() {
    double a, b, c;
    double e = 0.0001;

    std::cout << "Task 1" << std::endl;
    std::cout << "Enter a and b: ";
    std::cin >> a >> b;

    if (a >= b) {
        std::cout << "Error: a must be less than b" << std::endl;
        return;
    }

    if (f(a) * f(b) >= 0) {
        std::cout << "Error: method is not applicable" << std::endl;
        return;
    }

    while ((b - a) > e) {
        c = (a + b) / 2.0;

        if (f(c) == 0) {
            break;
        } else if (f(a) * f(c) < 0) {
            b = c;
        } else {
            a = c;
        }
    }

    double res = (a + b) / 2.0;
    std::cout << "Result = " << res << std::endl << std::endl;
}

// Второе задание: ряд Тейлора
void task2() {
    double h = 0.2;
    double e = 0.000001;

    std::cout << "Task 2" << std::endl;
    std::cout << std::setw(12) << "X"
              << std::setw(12) << "Y(x)"
              << std::setw(12) << "S(x)"
              << std::setw(8) << "N" << std::endl;

    std::cout << std::fixed << std::setprecision(6);

    for (double x = 0.0; x <= 1.0 + h / 2.0; x += h) {
        int n = 0;
        double y = func_y(x);
        double s = func_s(x, e, n);

        std::cout << std::setw(12) << x
                  << std::setw(12) << y
                  << std::setw(12) << s
                  << std::setw(8) << n << std::endl;
    }
}

int main() {
    task1();
    task2();
    return 0;
}
