#ifndef C_PLUS_PLUS_6_RANGE_LIST_H_
#define C_PLUS_PLUS_6_RANGE_LIST_H_

#include <iostream>
#include <stdexcept>
#include <vector>


/// <summary>Контейнер для хранения значений и поиска минимума и максимума.</summary>
/// <typeparam name="T">Тип хранимых значений с оператором меньше.</typeparam>
template <typename T>
class RangeList {
 public:
  /// <summary>Создаёт пустой контейнер.</summary>
  RangeList() = default;

  /// <summary>Возвращает количество хранимых значений.</summary>
  /// <returns>Размер контейнера.</returns>
  std::size_t Size() const { return values_.size(); }

  /// <summary>Проверяет, пуст ли контейнер.</summary>
  /// <returns>true, если контейнер пуст.</returns>
  bool Empty() const { return values_.empty(); }

  /// <summary>Добавляет значение в конец контейнера.</summary>
  /// <param name="value">Добавляемое значение.</param>
  void Add(const T& value) { values_.push_back(value); }

  /// <summary>Возвращает минимальное значение.</summary>
  /// <returns>Минимальное значение контейнера.</returns>
  /// <exception cref="std::out_of_range">Контейнер пуст.</exception>
  T Min() const {
    if (values_.empty()) {
      throw std::out_of_range("Нельзя найти минимум пустого RangeList.");
    }

    T result = values_.front();
    for (std::size_t i = 1; i < values_.size(); ++i) {
      if (values_[i] < result) {
        result = values_[i];
      }
    }
    return result;
  }

  /// <summary>Возвращает максимальное значение.</summary>
  /// <returns>Максимальное значение контейнера.</returns>
  /// <exception cref="std::out_of_range">Контейнер пуст.</exception>
  T Max() const {
    if (values_.empty()) {
      throw std::out_of_range("Нельзя найти максимум пустого RangeList.");
    }

    T result = values_.front();
    for (std::size_t i = 1; i < values_.size(); ++i) {
      if (values_[i] > result) {
        result = values_[i];
      }
    }
    return result;
  }

  /// <summary>Выводит элементы контейнера в порядке добавления.</summary>
  void Print() const {
    std::cout << '[';
    for (std::size_t i = 0; i < values_.size(); ++i) {
      if (i > 0) {
        std::cout << ", ";
      }
      std::cout << values_[i];
    }
    std::cout << "]\n";
  }

 private:
  std::vector<T> values_;
};

#endif  // C_PLUS_PLUS_6_RANGE_LIST_H_
