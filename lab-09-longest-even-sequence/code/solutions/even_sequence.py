from typing import Sequence, Union

import numpy as np


def create_even_mask(array: Union[np.ndarray, Sequence[int]]) -> np.ndarray:
    """
    Создаёт булеву маску чётности элементов массива.
    """
    return np.asarray(array) % 2 == 0


def longest_even_sequence(array: Union[np.ndarray, Sequence[int]]) -> int:
    """
    Находит длину самой длинной последовательности чётных чисел в массиве.
    """
    array = np.asarray(array)

    if array.size == 0:
        return 0

    even_mask = create_even_mask(array)

    if not np.any(even_mask):
        return 0

    diff_indices = np.where(np.diff(even_mask.astype(int)))[0] + 1
    all_indices = np.concatenate(([0], diff_indices, [len(array)]))
    sequence_lengths = np.diff(all_indices)
    even_sequence_lengths = sequence_lengths[even_mask[all_indices[:-1]]]
    return int(np.max(even_sequence_lengths))


if __name__ == "__main__":
    input_str = input("Введите числа через пробел: ")
    input_list = [int(x) for x in input_str.split()]
    input_arr = np.array(input_list, dtype=int)
    result = longest_even_sequence(input_arr)
    print(f"Самая длинная последовательность чётных чисел во введённом массиве: {result}")
