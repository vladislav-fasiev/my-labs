#include <iostream>

using namespace std;

void vvod(int s[12][15], int k, int l) {
    cout << "Vvedite elementi matrici:" << endl;
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < l; j++) {
            cin >> s[i][j];
        }
    }
}

void obrabotka(int s[12][15], int k, int l) {
    cout << "\nRezultat:" << endl;
    for (int i = 0; i < k; i++) {
        int maxLen = 0;
        long long maxProd = 0;

        int curLen = 0;
        long long curProd = 1;

        for (int j = 0; j < l; j++) {
            cout << s[i][j] << "\t";

            if (s[i][j] < 0) {
                curLen++;
                curProd *= s[i][j];
                if (curLen > maxLen) {
                    maxLen = curLen;
                    maxProd = curProd;
                }
            } else {
                curLen = 0;
                curProd = 1;
            }
        }

        cout << "| Dlina: " << maxLen << ", Proizvedenie: " << maxProd << endl;
    }
}

int main() {
    int s[12][15];
    int k, l;

    cout << "Vvedite k (<=12) i l (<=15): ";
    cin >> k >> l;

    if (k <= 0 || k > 12 || l <= 0 || l > 15) {
        cout << "Nevernie razmeri!" << endl;
        return 0;
    }

    vvod(s, k, l);
    obrabotka(s, k, l);

    return 0;
}
