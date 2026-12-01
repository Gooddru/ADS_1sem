/*
   Асимптотика Bucket Sort

   Временная сложность:
   1. Разбиение элементов на бакеты — это операция за время O(n), где n — количество элементов в массиве.
      Элементы разбиваются по индексам, которые рассчитываются как произведение значения элемента на количество бакетов.
   2. Сортировка каждого бакета происходит с использованием сортировки вставками, которая имеет временную сложность O(k^2) для каждого бакета, где k — количество элементов в бакете.
      Однако, в худшем случае, все элементы могут попасть в один бакет, что приведет к использованию сортировки вставками для всех элементов, что дает сложность O(n^2).
   3. Объединение всех бакетов в один массив также требует O(n) времени.

   Итого, общая временная сложность:
   - Худшая временная сложность: O(n * k), если все элементы попадают в один бакет, можно n^2(т.к. сортировка вставками может пройтись по всем элементам)
   - Средняя временная сложность: O(n * k), где k —  количество элементов в бакете.
   - Лучшая временная сложность: O(n), Лучший случай происходит, когда каждый блок получает одинаковое количество элементов.
   - В этом случае каждый вызов сортировки вставкой будет занимать постоянное время, поскольку количество элементов в каждом блоке будет постоянным (предполагая, что k линейно пропорционально n).
   - То есть значением k мы можем пренебречь

   Пространственная сложность:
   - Пространственная сложность алгоритма сортировки по бакетам составляет O(n * k), где n — количество элементов в массиве, а k — количество бакетов. Пространственная сложность зависит от размера массива и количества бакетов.

   Итого:
   - Временная сложность: O(n^2) (в худшем случае), O(n * k) (в лучшем случае)
   - Пространственная сложность: O(n * k)
   */

#include <iostream>
#include <vector>
#include <cassert>
#include <algorithm>

float findMin(const std::vector<float> &array) {
    float min = array[0];
    for (size_t i = 1; i < array.size(); ++i) {
        if (array[i] < min) min = array[i];
    }
    return min;
}

float findMax(const std::vector<float> &array) {
    float max = array[0];
    for (size_t i = 1; i < array.size(); ++i) {
        if (array[i] > max) max = array[i];
    }
    return max;
}

// Используем сортировку вставками для ВСТАВКИ значения в бакет
void insertionSort(std::vector<float> &bucket) {
    for (size_t i = 1; i < bucket.size(); ++i) {
        float key = bucket[i];
        int j = i - 1;
        while (j >= 0 && bucket[j] > key) {
            bucket[j + 1] = bucket[j];
            --j;
        }
        bucket[j + 1] = key;
    }
}

// Функция сортировки бакетом
void bucketSort(std::vector<float> &array) {
    if (array.empty()) {
        return;
    }

    float min = findMin(array);
    float max = findMax(array);
    if (min == max) {
        return;
    }

    const std::size_t bucketCount = array.size();
    std::vector<std::vector<float>> buckets(bucketCount);
    for (const float value : array) {
        const auto scaledIndex = static_cast<std::size_t>(
            (value - min) * static_cast<float>(bucketCount - 1) / (max - min));
        const std::size_t index = std::min(scaledIndex, bucketCount - 1);
        buckets[index].push_back(value);
    }

    for (auto &bucket : buckets) {
        if (!bucket.empty()) {
            insertionSort(bucket);
        }
    }

    size_t index = 0;
    for (const auto &bucket : buckets) {
        for (float value : bucket) {
            array[index++] = value;
        }
    }
}


// Напишем вспомогательную функцию, которая проверяет отсортирован ли массив.
bool isSorted(const std::vector<float> &array) {
    for (size_t i = 1; i < array.size(); i++) {
        if (array[i - 1] > array[i]) {
            return false;
        }
    }
    return true;
}

void runTests() {
    // Худший случай с 50 элементами, близкими по значению, чтобы они попали в один бакет
    std::vector<float> testarray(50, 100.0); // Заполняем вектор значениями около 100.0
    for (size_t i = 0; i < testarray.size(); ++i) {
        testarray[i] +=
                i * 0.001; // Небольшое отклонение, чтобы элементы не были одинаковыми(иначе какой смысл в сортировке)
    }
    bucketSort(testarray);
    assert(isSorted(testarray));

    // Худший случай (все элементы попадут в 1 бакет)
    std::vector<float> worstCase = {1.001, 1.002, 1.003, 1.004, 1.005, 1.006, 1.007, 1.008, 1.009, 1.010};
    bucketSort(worstCase);
    assert(isSorted(worstCase));

    // Средний случай (все элементы распределены равномерно по бакетам)
    std::vector<float> averageCase = {0.25, 0.75, 0.5, 1.25, 1.75, 1.5, 2.25, 2.75, 2.5, 3.0};
    bucketSort(averageCase);
    assert(isSorted(averageCase));

    // Лучший случай (для каждого элемента будет создан свой бакет и не придется ничего сортировать)
    std::vector<float> bestCase = {0.1, 0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 4.5};
    bucketSort(bestCase);
    assert(isSorted(bestCase));

    std::vector<float> constantValues(3, 2.0f);
    bucketSort(constantValues);
    assert(isSorted(constantValues));

    std::vector<float> emptyValues;
    bucketSort(emptyValues);
    assert(isSorted(emptyValues));

    std::cout << "Все тесты пройдены." << std::endl;
}

int main() {
    runTests();

    int n;
    std::cout << "Введите количество элементов: ";
    if (!(std::cin >> n) || n < 0) {
        std::cerr << "Ошибка: укажите неотрицательное количество элементов.\n";
        return 1;
    }

    std::vector<float> array(n);
    std::cout << "Введите элементы:\n";
    for (int i = 0; i < n; ++i) {
        if (!(std::cin >> array[i])) {
            std::cerr << "Ошибка: не удалось прочитать элементы массива.\n";
            return 1;
        }
    }


    bucketSort(array);

    std::cout << "Отсортированный массив:\n";
    for (std::size_t i = 0; i < array.size(); ++i) {
        std::cout << array[i] << " ";
    }
    std::cout << std::endl;

    return 0;
}
