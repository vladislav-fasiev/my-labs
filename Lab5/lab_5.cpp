#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>

struct Finance {
    char cat[20];
    double dohod;
    double rashod;
    double ostatok;
};

void show(struct Finance a[], int n) {
    int i;
    if (n == 0) {
        printf("Massiv pust!\n");
        return;
    }
    printf("\nN  Kategoriya           Dohod      Rashod     Ostatok\n");
    for (i = 0; i < n; i++) {
        printf("%-2d %-20s %-10.2lf %-10.2lf %-10.2lf\n",
               i + 1, a[i].cat, a[i].dohod, a[i].rashod, a[i].ostatok);
    }
    printf("\n");
}

void add(struct Finance a[], int *n) {
    if (*n >= 20) {
        printf("Oshibka! Massiv zapolnen (max 20).\n");
        return;
    }
    printf("Vvedite kategoriyu (latinicey): ");
    scanf("%s", a[*n].cat);
    printf("Vvedite dohody: ");
    scanf("%lf", &a[*n].dohod);
    printf("Vvedite rashody: ");
    scanf("%lf", &a[*n].rashod);
    printf("Vvedite ostatok: ");
    scanf("%lf", &a[*n].ostatok);

    (*n)++;
    printf("Zapis dobavlena!\n\n");
}

void del(struct Finance a[], int *n) {
    int k, i;
    if (*n == 0) {
        printf("Massiv pust!\n");
        return;
    }
    printf("Vvedite nomer zapisi dlya udaleniya (1-%d): ", *n);
    scanf("%d", &k);

    if (k < 1 || k > *n) {
        printf("Neverniy nomer!\n\n");
        return;
    }

    for (i = k - 1; i < *n - 1; i++) {
        a[i] = a[i + 1];
    }
    (*n)--;
    printf("Zapis udalena!\n\n");
}

void save(struct Finance a[], int n) {
    FILE *f = fopen("data.bin", "wb");
    if (f == NULL) {
        printf("Oshibka otkritiya faila!\n");
        return;
    }
    fwrite(&n, sizeof(int), 1, f);
    fwrite(a, sizeof(struct Finance), n, f);
    fclose(f);
    printf("Sohraneno v fail data.bin\n\n");
}

void load(struct Finance a[], int *n) {
    FILE *f = fopen("data.bin", "rb");
    if (f == NULL) {
        printf("Fail ne naiden!\n\n");
        return;
    }
    fread(n, sizeof(int), 1, f);
    fread(a, sizeof(struct Finance), *n, f);
    fclose(f);
    printf("Zagruzheno iz faila:\n");
    show(a, *n);
}

int main() {
    setlocale(LC_ALL, "Russian");
    struct Finance a[20];
    int n = 3; // fakticheskiy razmer
    int menu;

    // 3 nachalnye zapisi
    strcpy(a[0].cat, "Salary");
    a[0].dohod = 50000; a[0].rashod = 15000; a[0].ostatok = 35000;

    strcpy(a[1].cat, "Food");
    a[1].dohod = 0; a[1].rashod = 12000; a[1].ostatok = 23000;

    strcpy(a[2].cat, "Bonus");
    a[2].dohod = 10000; a[2].rashod = 2000; a[2].ostatok = 31000;

    do {
        printf("1. Vyvod massiva na ekran\n");
        printf("2. Dobavlenie elementa\n");
        printf("3. Udalenie elementa\n");
        printf("4. Zapis massiva v fail\n");
        printf("5. Chtenie iz faila s vyvodom\n");
        printf("6. Vyhod\n");
        printf("Vyberite punkt: ");
        scanf("%d", &menu);

        switch (menu) {
            case 1: show(a, n); break;
            case 2: add(a, &n); break;
            case 3: del(a, &n); break;
            case 4: save(a, n); break;
            case 5: load(a, &n); break;
            case 6: printf("Vyhod...\n"); break;
            default: printf("Neverniy vvod!\n\n");
        }
    } while (menu != 6);

    return 0;
}
