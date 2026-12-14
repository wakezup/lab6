#ifndef C_PLUS_PLUS_6_DISTINCT_COUNT_H_
#define C_PLUS_PLUS_6_DISTINCT_COUNT_H_

#include <cstddef>
#include <vector>


/// <summary>Считает количество различных значений в векторе.</summary>
/// <typeparam name="T">Тип элементов, поддерживающий сравнение на равенство.</typeparam>
/// <param name="values">Исходная коллекция, которая не изменяется.</param>
/// <returns>Количество различных элементов.</returns>
template <typename T>
std::size_t CountDistinct(const std::vector<T>& values) {
  std::size_t distinct_count = 0;

  for (std::size_t i = 0; i < values.size(); ++i) {
    bool appeared_earlier = false;
    for (std::size_t j = 0; j < i; ++j) {
      if (values[i] == values[j]) {
        appeared_earlier = true;
        break;
      }
    }

    if (!appeared_earlier) {
      ++distinct_count;
    }
  }

  return distinct_count;
}

#endif  // C_PLUS_PLUS_6_DISTINCT_COUNT_H_
