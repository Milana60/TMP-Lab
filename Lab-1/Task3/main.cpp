#include <iostream>
#include "ArrayLib.h"

void testArray(const int* values, int size)
{
    std::cout << "\nArray: { ";

    for (int i = 0; i < size; i++)
    {
        std::cout << values[i] << " ";
    }

    std::cout << "}" << std::endl;

    std::cout << "Sum: "
              << array_sum(values, size) << std::endl;

    std::cout << "Min: "
              << array_min(values, size) << std::endl;

    std::cout << "Max: "
              << array_max(values, size) << std::endl;

    std::cout << "Average: "
              << array_average(values, size) << std::endl;

    std::cout << "Count greater than 4: "
              << count_greater(values, size, 4) << std::endl;
}

int main()
{
    int values1[] = { 4, -2, 7, 10, 1 };
    int values2[] = { 5 };
    int values3[] = { -4, -8, -1 };
    int values4[] = { 0, 0, 0 };

    int size1 = sizeof(values1) / sizeof(values1[0]);
    int size2 = sizeof(values2) / sizeof(values2[0]);
    int size3 = sizeof(values3) / sizeof(values3[0]);
    int size4 = sizeof(values4) / sizeof(values4[0]);

    std::cout << "===== ARRAY LIBRARY TEST =====" << std::endl;

    testArray(values1, size1);
    testArray(values2, size2);
    testArray(values3, size3);
    testArray(values4, size4);

    return 0;
}
