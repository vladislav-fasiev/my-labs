#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <clocale>

const int MAX_KEYS = 20;
const int ASCII_SIZE = 128;

int buildKeys(const std::string& filename, int keys[MAX_KEYS]) {
    std::ifstream fin(filename);
    if (!fin.is_open()) {
        std::cout << "Ошибка: не удалось открыть файл " << filename << "\n";
        return 0;
    }

    std::string word;
    int count = 0;

    while (count < MAX_KEYS && (fin >> word)) {
        int sum = 0;
        for (size_t i = 0; i < word.length(); i++) {
            sum += static_cast<unsigned char>(word[i]);
        }
        keys[count] = sum % ASCII_SIZE;
        count++;
    }

    fin.close();
    return count;
}

int encodeFile(const std::string& srcFile, const std::string& encFile,
               const int keys[MAX_KEYS], int keyCount, int stat[ASCII_SIZE][ASCII_SIZE]) {
    std::ifstream fin(srcFile, std::ios::binary);
    std::ofstream fout(encFile, std::ios::binary);

    if (!fin.is_open() || !fout.is_open()) {
        std::cout << "Ошибка при открытии файлов для кодирования!\n";
        return 0;
    }

    for (int i = 0; i < ASCII_SIZE; i++) {
        for (int j = 0; j < ASCII_SIZE; j++) {
            stat[i][j] = 0;
        }
    }

    char ch;
    int pos = 0;
    while (fin.get(ch)) {
        unsigned char uCh = static_cast<unsigned char>(ch) % ASCII_SIZE;
        int shift = keys[pos % keyCount];
        unsigned char encCh = (uCh + shift) % ASCII_SIZE;

        stat[uCh][encCh]++;
        fout.put(static_cast<char>(encCh));
        pos++;
    }

    fin.close();
    fout.close();
    return pos;
}

void decodeFile(const std::string& encFile, const std::string& decFile,
                const int keys[MAX_KEYS], int keyCount) {
    std::ifstream fin(encFile, std::ios::binary);
    std::ofstream fout(decFile, std::ios::binary);

    if (!fin.is_open() || !fout.is_open()) {
        std::cout << "Ошибка при открытии файлов для декодирования!\n";
        return;
    }

    char ch;
    int pos = 0;
    while (fin.get(ch)) {
        unsigned char uEnc = static_cast<unsigned char>(ch) % ASCII_SIZE;
        int shift = keys[pos % keyCount];
        unsigned char decCh = (uEnc - shift + ASCII_SIZE) % ASCII_SIZE;

        fout.put(static_cast<char>(decCh));
        pos++;
    }

    fin.close();
    fout.close();
}

void showStatistics(char target, const int stat[ASCII_SIZE][ASCII_SIZE],
                    int keyCount, int sourceLen) {
    unsigned char uTarget = static_cast<unsigned char>(target) % ASCII_SIZE;
    int totalInSource = 0;
    int variantsCount = 0;

    for (int j = 0; j < ASCII_SIZE; j++) {
        if (stat[uTarget][j] > 0) {
            totalInSource += stat[uTarget][j];
            variantsCount++;
        }
    }

    std::cout << "\n+----------+----------------+---------------+-----------------+--------------+\n";
    std::cout << "| символ   | кол-во в исх-ом| кол-во вар-ов | размер блокнота | длина исх-ый |\n";
    std::cout << "+----------+----------------+---------------+-----------------+--------------+\n";
    std::cout << "|    '" << target << "'   | "
              << std::setw(14) << totalInSource << " | "
              << std::setw(13) << variantsCount << " | "
              << std::setw(15) << keyCount << " | "
              << std::setw(12) << sourceLen << " |\n";
    std::cout << "+----------+----------------+---------------+-----------------+--------------+\n";

    if (totalInSource == 0) {
        std::cout << "Символ '" << target << "' не встречался в исходном тексте.\n";
    } else {
        std::cout << "Детализация кодирования:\n";
        for (int j = 0; j < ASCII_SIZE; j++) {
            if (stat[uTarget][j] > 0) {
                char codeChar = static_cast<char>(j);
                std::cout << "Символ '" << target << "' закодирован символом ";
                if (j >= 32 && j <= 126) {
                    std::cout << "'" << codeChar << "'";
                } else {
                    std::cout << "[ASCII " << j << "]";
                }
                std::cout << " " << stat[uTarget][j] << " раз(а)\n";
            }
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    std::ifstream checkKey("key.txt");
    if (!checkKey.is_open()) {
        std::ofstream createKey("key.txt");
        createKey << "alpha bravo charlie delta echo foxtrot golf hotel india juliet "
                  << "kilo lima mike november oscar papa quebec romeo sierra tango";
        createKey.close();
    } else {
        checkKey.close();
    }

    std::ifstream checkSrc("source.txt");
    if (!checkSrc.is_open()) {
        std::ofstream createSrc("source.txt");
        createSrc << "Hello world! Programming in C++ is very interesting and useful.";
        createSrc.close();
    } else {
        checkSrc.close();
    }

    int keys[MAX_KEYS];
    int stat[ASCII_SIZE][ASCII_SIZE];

    int keyCount = buildKeys("key.txt", keys);
    if (keyCount == 0) {
        std::cout << "Кодовый блокнот пуст или не найден!\n";
        return 1;
    }

    int sourceLen = encodeFile("source.txt", "encoded.txt", keys, keyCount, stat);

    decodeFile("encoded.txt", "decoded.txt", keys, keyCount);

    std::cout << "Файлы encoded.txt и decoded.txt успешно сформированы!\n";
    std::cout << "Загружено ключей из блокнота: " << keyCount
              << ", длина текста: " << sourceLen << " симв.\n";

    int choice;
    do {
        std::cout << "\n1. Показать статистику по символу\n";
        std::cout << "0. Выход\n";
        std::cout << "Выберите действие: ";
        std::cin >> choice;

        if (choice == 1) {
            char ch;
            std::cout << "Введите символ из исходного текста: ";
            std::cin >> ch;
            showStatistics(ch, stat, keyCount, sourceLen);
        }
    } while (choice != 0);

    return 0;
}
