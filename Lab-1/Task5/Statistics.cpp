#include "Statistics.h"

int stats_sum(const int* data, int size) {
    if (data == nullptr || size <= 0)
        return 0;

    int sum = 0;

    for (int i = 0; i < size; i++) {
        sum += data[i];
    }

    return sum;
}

double stats_average(const int* data, int size) {
    if (data == nullptr || size <= 0)
        return 0.0;

    return static_cast<double>(stats_sum(data, size)) / size;
}

int stats_count_positive(const int* data, int size) {
    if (data == nullptr || size <= 0)
        return 0;

    int count = 0;

    for (int i = 0; i < size; i++) {
        if (data[i] > 0) {
            count++;
        }
    }

    return count;
}

int stats_count_negative(const int* data, int size) {
    if (data == nullptr || size <= 0)
        return 0;

    int count = 0;

    for (int i = 0; i < size; i++) {
        if (data[i] < 0) {
            count++;
        }
    }

    return count;
}

const char* stats_version() {
    return "Statistics DLL version 1.0";
}