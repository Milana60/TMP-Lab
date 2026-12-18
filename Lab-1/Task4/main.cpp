#include <iostream>
#include <windows.h>
#include <limits>

using namespace std;

using RectangleAreaFunction = double(*)(double, double);
using CircleAreaFunction = double(*)(double);

int main() 
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    
    HMODULE library = LoadLibraryA("Geometry.dll");

    if (library == nullptr) {
        cout << "Ошибка: не удалось загрузить Geometry.dll\n";
        return 1;
    }

    auto rectangle_area = reinterpret_cast<RectangleAreaFunction>(
        GetProcAddress(library, "rectangle_area"));

    auto circle_area = reinterpret_cast<CircleAreaFunction>(
        GetProcAddress(library, "circle_area"));

    if (rectangle_area == nullptr || circle_area == nullptr) {
        cout << "Ошибка: функция не найдена в DLL\n";
        FreeLibrary(library);
        return 1;
    }

    int choice;

    cout << "Выберите фигуру:\n";
    cout << "1. Прямоугольник\n";
    cout << "2. Круг\n";
    cout << "Ваш выбор: ";

    if (!(cin >> choice)) {
        cout << "Ошибка: нужно ввести число.\n";
        FreeLibrary(library);
        return 1;
    }

    if (choice == 1) {
        double width, height;

        cout << "Введите ширину: ";
        if (!(cin >> width) || width < 0) {
            cout << "Ошибка: неверная ширина.\n";
            FreeLibrary(library);
            return 1;
        }

        cout << "Введите высоту: ";
        if (!(cin >> height) || height < 0) {
            cout << "Ошибка: неверная высота.\n";
            FreeLibrary(library);
            return 1;
        }

        cout << "Площадь прямоугольника: "
             << rectangle_area(width, height) << endl;
    }
    else if (choice == 2) {
        double radius;

        cout << "Введите радиус: ";
        if (!(cin >> radius) || radius < 0) {
            cout << "Ошибка: неверный радиус.\n";
            FreeLibrary(library);
            return 1;
        }

        cout << "Площадь круга: "
             << circle_area(radius) << endl;
    }
    else {
        cout << "Ошибка: выберите 1 или 2.\n";
    }

    FreeLibrary(library);

    return 0;
}