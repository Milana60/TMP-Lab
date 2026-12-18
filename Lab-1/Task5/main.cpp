#include <iostream>
#include <windows.h>
#include "Statistics.h"

using namespace std;


using StatsSumFunction = int(*)(const int*, int);
using StatsAverageFunction = double(*)(const int*, int);
using StatsCountFunction = int(*)(const int*, int);
using StatsVersionFunction = const char*(*)();

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    HMODULE library = LoadLibraryA("Statistics.dll");

    if (library == nullptr) {
        cout << "Ошибка: не удалось загрузить Statistics.dll\n";
        return 1;
    }

    auto stats_sum = reinterpret_cast<StatsSumFunction>(
        GetProcAddress(library, "stats_sum"));

    auto stats_average = reinterpret_cast<StatsAverageFunction>(
        GetProcAddress(library, "stats_average"));

    auto stats_count_positive = reinterpret_cast<StatsCountFunction>(
        GetProcAddress(library, "stats_count_positive"));

    auto stats_count_negative = reinterpret_cast<StatsCountFunction>(
        GetProcAddress(library, "stats_count_negative"));

    auto stats_version = reinterpret_cast<StatsVersionFunction>(
        GetProcAddress(library, "stats_version"));

    if (!stats_sum || !stats_average ||
        !stats_count_positive || !stats_count_negative ||
        !stats_version) {

        cout << "Ошибка: не найдена одна из функций DLL.\n";
        FreeLibrary(library);
        return 1;
    }

    int values[] = {
        12, -4, 0, 7, -9,
        15, 3, -1, 8, 0
    };

    int size = sizeof(values) / sizeof(values[0]);

    cout << "Исходный массив: ";

    for (int i = 0; i < size; i++) {
        cout << values[i] << " ";
    }

    cout << "\n\n";

    cout << "Сумма: "
         << stats_sum(values, size) << endl;

    cout << "Среднее значение: "
         << stats_average(values, size) << endl;

    cout << "Количество положительных чисел: "
         << stats_count_positive(values, size) << endl;

    cout << "Количество отрицательных чисел: "
         << stats_count_negative(values, size) << endl;

    cout << "Версия библиотеки: "
         << stats_version() << endl;

    
    FreeLibrary(library);

    return 0;
}