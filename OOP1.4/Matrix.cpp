#include "Matrix.h"
#include <iostream>
#include <windows.h> // Для кодування (якщо Windows)

void showMenu() {
    std::cout << "\n--- МЕНЮ МАТРИЦЬ ---\n";
    std::cout << "1. Ввести матрицю А\n";
    std::cout << "2. Вивести матрицю А (Display/toString)\n";
    std::cout << "3. Перевірити типи матриці А\n";
    std::cout << "4. Помножити А на число\n";
    std::cout << "5. Додати матрицю Б до А\n";
    std::cout << "0. Вихід\n";
    std::cout << "Вибір: ";
}

int main() {
    SetConsoleCP(1251); SetConsoleOutputCP(1251); // Кириличний вивід

    Matrix A, B;
    int choice;

    do {
        showMenu();
        std::cin >> choice;

        switch (choice) {
        case 1: {
            int r, c;
            std::cout << "Рядки та стовпці: "; std::cin >> r >> c;
            if (A.Init(r, c)) A.Read();
            else std::cout << "Помилка ініціалізації!\n";
            break;
        }
        case 2:
            A.Display();
            break;
        case 3:
            std::cout << "Квадратна: " << (A.isSquare() ? "Так" : "Ні") << "\n";
            std::cout << "Нульова: " << (A.isZero() ? "Так" : "Ні") << "\n";
            std::cout << "Діагональна: " << (A.isDiagonal() ? "Так" : "Ні") << "\n";
            std::cout << "Симетрична: " << (A.isSymmetric() ? "Так" : "Ні") << "\n";
            break;
        case 4: {
            double n;
            std::cout << "Введіть число: "; std::cin >> n;
            Matrix res = A.mulNum(n);
            res.Display();
            break;
        }
        case 5: {
            std::cout << "Створення матриці Б для додавання:\n";
            B.Init(A.getRows(), A.getCols());
            B.Read();
            Matrix sum = A.add(B);
            std::cout << "Результат:\n";
            sum.Display();
            break;
        }
        }
    } while (choice != 0);

    return 0;
}
