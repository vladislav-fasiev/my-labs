#include <iostream>
#include <ctime>

using namespace std;

void zapolnit(int a[], size_t n) {
    for (size_t i = 0; i < n; i++) {
        a[i] = rand() % 100;
    }
}

void kopirovat(int a[], int b[], size_t n) {
    for (size_t i = 0; i < n; i++) {
        b[i] = a[i];
    }
}

void vyvod(int a[], size_t n) {
    for (size_t i = 0; i < n; i++) {
        cout << a[i] << " ";
    }
    cout << endl;
}

void vibor(int a[], size_t n, size_t &s, size_t &p, bool vozrast) {
    s = 0;
    p = 0;

    for (size_t i = 0; i < n - 1; i++) {
        size_t min = i;
        for (size_t j = i + 1; j < n; j++) {
            s++;
            if (vozrast == true) {
                if (a[j] < a[min]) {
                    min = j;
                }
            } else {
                if (a[j] > a[min]) {
                    min = j;
                }
            }
        }
        if (i != min) {
            swap(a[i], a[min]);
            p++;
        }
    }
}

void puzirek(int a[], size_t n, size_t &s, size_t &p, bool vozrast) {
    s = 0;
    p = 0;

    size_t i = 0;
    bool t = true;
    while (t) {
        t = false;
        for (size_t j = 0; j < n - i - 1; j++) {
            s++;
            if (vozrast == true) {
                if (a[j] > a[j + 1]) {
                    swap(a[j], a[j + 1]);
                    p++;
                    t = true;
                }
            } else {
                if (a[j] < a[j + 1]) {
                    swap(a[j], a[j + 1]);
                    p++;
                    t = true;
                }
            }
        }
        i++;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(NULL));

    const size_t n = 8;
    int a[n];
    int b[n];
    int c[n];

    size_t s = 0;
    size_t p = 0;

    zapolnit(a, n);
    kopirovat(a, b, n);
    kopirovat(a, c, n);

    cout << "Ishodniy massiv: ";
    vyvod(a, n);
    cout << endl;

    cout << "1. Po vozrastaniyu:" << endl;
    vibor(b, n, s, p, true);
    cout << "Vibor: ";
    vyvod(b, n);
    cout << "Sravneniy: " << s << ", Perestanovok: " << p << endl;

    puzirek(c, n, s, p, true);
    cout << "Puzirek: ";
    vyvod(c, n);
    cout << "Sravneniy: " << s << ", Perestanovok: " << p << endl;
    cout << endl;

    cout << "2. Povtorno po vozrastaniyu:" << endl;
    vibor(b, n, s, p, true);
    cout << "Vibor: ";
    vyvod(b, n);
    cout << "Sravneniy: " << s << ", Perestanovok: " << p << endl;

    puzirek(c, n, s, p, true);
    cout << "Puzirek: ";
    vyvod(c, n);
    cout << "Sravneniy: " << s << ", Perestanovok: " << p << endl;
    cout << endl;

    cout << "3. Po ubivaniyu:" << endl;
    vibor(b, n, s, p, false);
    cout << "Vibor: ";
    vyvod(b, n);
    cout << "Sravneniy: " << s << ", Perestanovok: " << p << endl;

    puzirek(c, n, s, p, false);
    cout << "Puzirek: ";
    vyvod(c, n);
    cout << "Sravneniy: " << s << ", Perestanovok: " << p << endl;

    return 0;
}
