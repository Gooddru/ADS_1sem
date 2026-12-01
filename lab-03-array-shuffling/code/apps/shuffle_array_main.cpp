// Задача: Перемешивание элементов массива
// Cама функция перемешивание массива реализована с помощью алгоритма Фишера, который работает за О(N)
// О(N) - ибо цикл один, а все операции в нем работают за О(1), где N - размер массива

#include <iostream>
#include "../algorithms/shuffle_array.hpp"

int main() {
    // Запускаем функцию с тестами
    if (runTests()) {
        std::cout << "Все тесты пройдены." << std::endl;
    } else {
        std::cerr << "Ошибка: тесты не пройдены." << std::endl;
        return 1;
    }

    int size;
    std::cout << "Введите размер массива: ";
    if (!(std::cin >> size) || size < 0) {
        std::cerr << "Ошибка: укажите неотрицательный размер массива.\n";
        return 1;
    }

    int *array = new int[size];
    std::cout << "Введите элементы массива: ";
    for (int i = 0; i < size; ++i) {
        if (!(std::cin >> array[i])) {
            std::cerr << "Ошибка: не удалось прочитать элементы массива.\n";
            delete[] array;
            return 1;
        }
    }

    shuffleArray(array, size);

    std::cout << "Перемешанный массив: ";
    for (int i = 0; i < size; ++i) {
        std::cout << array[i] << " ";
    }
    std::cout << std::endl;

    delete[] array;
    return 0;
}

