#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "DistinctCount.h"
#include "Input.h"
#include "RangeList.h"
#include "Record.h"
#include "Rental.h"


namespace {
/// <summary>Демонстрирует производные классы базового класса Rental.</summary>
void Task1() {
  std::cout << "\n--- Задание 1: Аренда ---\n";
  std::cout << "1. Почасовая аренда\n";
  std::cout << "2. Посуточная аренда\n";
  std::cout << "3. Долгосрочная аренда\n";
  std::cout << "4. Назад\n";

  int choice = ReadIntInRange("Введите номер варианта: ", 1, 4);

  switch (choice) {
    case 1: {
      try {
        std::string name = ReadName();
        double hours = ReadPositiveDouble("Количество часов: ");
        double rate = ReadPositiveDouble("Почасовая ставка, руб.: ");
        HourlyRental rental(name, hours, rate);
        std::cout << '\n';
        rental.Print();
      } catch (const std::invalid_argument& error) {
        std::cout << "[ОШИБКА] " << error.what() << '\n';
      }
      break;
    } case 2: {
      try {
        std::string name = ReadName();
        int days = ReadNonNegativeInt("Количество суток: ");
        double rate = ReadPositiveDouble("Суточная ставка, руб.: ");
        double surcharge =
            ReadNonNegativeDouble("Дополнительный сбор, руб.: ");
        DailyRental rental(name, days, rate, surcharge);
        std::cout << '\n';
        rental.Print();
      } catch (const std::invalid_argument& error) {
        std::cout << "[ОШИБКА] " << error.what() << '\n';
      }
      break;
    } case 3: {
      try {
        std::string name = ReadName();
        int days = ReadNonNegativeInt("Количество суток: ");
        double rate = ReadPositiveDouble("Суточная ставка, руб.: ");
        double discount =
            ReadDoubleInRange("Скидка, % (0-100): ", 0.0, 100.0);
        LongTermRental rental(name, days, rate, discount);
        std::cout << '\n';
        rental.Print();
      } catch (const std::invalid_argument& error) {
        std::cout << "[ОШИБКА] " << error.what() << '\n';
      }
      break;
    } case 4: 
      break;
    default: 
      std::cout << "[ОШИБКА] Некорректный номер варианта";
      break;
  }
}

/// <summary>Обрабатывает коллекцию объектов аренды через указатели на базовый класс.</summary>
/// <param name="rentals">Коллекция объектов аренды.</param>
void ProcessRentals(const std::vector<std::unique_ptr<Rental>>& rentals) {
  std::cout << "\n[ИНФО] Обработка коллекции через Rental:\n";

  if (rentals.empty()) {
    std::cout << "[ИНФО] Коллекция пуста.\n";
    std::cout << "[ИНФО] Сумма значений: 0.00 руб.\n";
    std::cout << "[ИНФО] Среднее значение не вычисляется.\n";
    std::cout << "[ИНФО] Максимальный объект отсутствует.\n";
    return;
  }

  double sum = 0.0;
  const Rental* maximum = nullptr;
  double maximum_value = 0.0;

  for (std::size_t i = 0; i < rentals.size(); ++i) {
    std::cout << "\n[ИНФО] Объект " << i + 1 << ":\n";
    rentals[i]->Print();

    const double current_value = rentals[i]->Value();
    std::cout << "[ИНФО] Вычисленное значение: " << std::fixed << std::setprecision(2)
              << current_value << " руб.\n";

    sum += current_value;
    if (maximum == nullptr || current_value > maximum_value) {
      maximum = rentals[i].get();
      maximum_value = current_value;
    }
  }

  std::cout << "\n[ИНФО] Сумма значений: " << sum << " руб.\n";
  std::cout << "[ИНФО] Среднее значение: " << std::fixed
            << std::setprecision(2) << sum / static_cast<double>(rentals.size())
            << " руб.\n";
  std::cout << "[ИНФО] Объект с максимальным значением:\n";
  maximum->Print();
  std::cout << "[ИНФО] Максимальное значение: " << maximum_value << " руб.\n";
}

/// <summary>Демонстрирует полиморфную обработку коллекции аренды.</summary>
void Task2() {
  std::cout << "\n--- Задание 2: Абстрактный базовый класс и коллекция ---\n";

  int num_rentals = ReadNonNegativeInt("Введите количество объектов аренды"
                                       " каждого типа (неотрицательное): ");

  std::vector<std::unique_ptr<Rental>> rentals;
  rentals.reserve(num_rentals * 3);

  for (int i = 0; i < num_rentals; i ++) {
    std::cout << "[ИНФО] Почасовая аренда #" << i + 1 << ":\n";
    std::string name = ReadName();
    double hours = ReadPositiveDouble("Количество часов: ");
    double rate = ReadPositiveDouble("Почасовая ставка, руб.: ");
    rentals.push_back(std::make_unique<HourlyRental>(name, hours, rate));
  }

  for (int i = 0; i < num_rentals; i ++) {
    std::cout << "[ИНФО] Посуточная аренда #" << i + 1 << ":\n";
    std::string name = ReadName();
    int days = ReadNonNegativeInt("Количество суток: ");
    double daily_rate = ReadPositiveDouble("Суточная ставка, руб.: ");
    double surcharge = ReadNonNegativeDouble("Дополнительный сбор, руб.: ");
    rentals.push_back(std::make_unique<DailyRental>(name, days, daily_rate, surcharge));
  }

  for (int i = 0; i < num_rentals; i ++) {
    std::cout << "[ИНФО] Долгосрочная аренда #" << i + 1 << ":\n";
    std::string name = ReadName();
    int days = ReadNonNegativeInt("Количество суток: ");
    double daily_rate = ReadPositiveDouble("Суточная ставка, руб.: ");
    double discount = ReadDoubleInRange("Скидка, % (0-100): ", 0.0, 100.0);
    rentals.push_back(std::make_unique<LongTermRental>(name, days, daily_rate, discount));
  }

  ProcessRentals(rentals);

  rentals.clear();
  std::cout << "\n[ИНФО] Коллекция очищена. Размер коллекции: " << rentals.size() << ".\n";
}

/// <summary>Считывает коллекции разных типов и считает уникальные элементы.</summary>
void Task3() {
  std::cout << "\n--- Задание 3: Подсчёт различных элементов ---\n";

  std::cout << "Выберите тип элементов:\n";
  std::cout << "1. int\n";
  std::cout << "2. double\n";
  std::cout << "3. std::string\n";
  std::cout << "4. Назад\n";
  const int choice = ReadIntInRange("Номер варианта: ", 1, 4);
  
  switch (choice) {
    case 1: {
      const int count = ReadNonNegativeInt("Количество элементов"
                                           " в коллекции: ");
      std::vector<int> integers;
      integers.reserve(count);
      std::cout << "[ВВОД] Введите целые числа:\n";
      for (int i = 0; i < count; ++i) {
        integers.push_back(ReadInt("Элемент " + std::to_string(i + 1) + ": "));
      }
      std::cout << "Целые числа (размер " << integers.size()
                << "): различных элементов = " << CountDistinct(integers)
                << '\n';
      break;
    } case 2: {
      const int count = ReadNonNegativeInt("Количество элементов"
                                           " в коллекции: ");
      std::vector<double> doubles;
      doubles.reserve(count);
      std::cout << "[ВВОД] Введите вещественные числа:\n";
      for (int i = 0; i < count; ++i) {
        doubles.push_back(ReadDouble("Элемент " + std::to_string(i + 1) + ": "));
      }
      std::cout << "Вещественные числа (размер " << doubles.size()
                << "): различных элементов = " << CountDistinct(doubles) << '\n';
      break;
    } case 3: {
      const int count = ReadNonNegativeInt("Количество элементов"
                                           " в коллекции: ");
      std::vector<std::string> strings;
      strings.reserve(count);
      std::cout << "[ВВОД] Введите строки:\n";
      for (int i = 0; i < count; ++i) {
        strings.push_back(ReadString("Элемент " + std::to_string(i + 1) + ": "));
      }
      std::cout << "Строки (размер " << strings.size()
                << "): различных элементов = " << CountDistinct(strings) << '\n';
      break;
    } case 4:
      break;
    default:
      std::cout << "[ОШИБКА] Неверный выбор типа.\n";
      break;
  }
}

/// <summary>Показывает операции RangeList для заданного типа элементов.</summary>
/// <typeparam name="T">Тип элементов контейнера.</typeparam>
/// <param name="label">Название типа для вывода.</param>
/// <param name="values">Значения для добавления, включая повтор.</param>
template <typename T>
void DemonstrateRangeList(const RangeList<T>& list) {
  std::cout << "После добавления элементов: empty = " << list.Empty()
            << ", size = " << list.Size() << '\n';

  if (!list.Empty()) {
    std::cout << "Элементы: ";
    list.Print();
  }

  try {
    std::cout << "Минимум: " << list.Min() << '\n';
  } catch (const std::out_of_range& error) {
    std::cout << "[ОШИБКА] " << error.what() << '\n';
  }

  try {
    std::cout << "Максимум: " << list.Max() << '\n';
  } catch (const std::out_of_range& error) {
    std::cout << "[ОШИБКА] " << error.what() << '\n';
  }
}

/// <summary>Демонстрирует шаблонный контейнер RangeList для трёх типов.</summary>
void Task4() {
  std::cout << "\n--- Задание 4: RangeList ---\n";
  std::cout << "Выберите тип элементов:\n";
  std::cout << "1. int\n";
  std::cout << "2. std::string\n";
  std::cout << "3. Record\n";
  std::cout << "4. Назад\n";

  int choice = ReadIntInRange("Номер варианта: ", 1, 4);

  switch (choice) {
    case 1: {
      RangeList<int> list;
      int size = ReadNonNegativeInt("Введите количество элементов: ");
      for (int i = 0; i < size; ++i) {
        int element = ReadInt("Введите целое число: ");
        list.Add(element);
      }
      DemonstrateRangeList(list); 
      break;
    } case 2: {
      RangeList<std::string> list;
      int size = ReadNonNegativeInt("Введите количество элементов: ");
      for (int i = 0; i < size; ++i) {
        std::string element = ReadString("Введите строку: ");
        list.Add(element);
      }
      DemonstrateRangeList(list); 
      break;
    } case 3: {
      RangeList<Record> list;
      int size = ReadNonNegativeInt("Введите количество элементов: ");
      for (int i = 0; i < size; ++i) {
        int id = ReadInt("Введите id записи: ");
        std::string name = ReadString("Введите имя записи: ");
        Record element(id, name);
        list.Add(element);
      }
      DemonstrateRangeList(list); 
      break;
    } case 4: 
      break;
    default: 
      std::cout << "[ОШИБКА] Некорректный номер варианта\n";
      break;
  }
}

/// <summary>Показывает главное меню работы проекта.</summary>
void ShowMenu() {
    std::cout << "\n===== Лабораторная работа, вариант 12 =====\n";
    std::cout << "1. Задание 1: Аренда\n";
    std::cout << "2. Задание 2: Абстрактный класс и коллекция\n";
    std::cout << "3. Задание 3: Подсчёт различных элементов\n";
    std::cout << "4. Задание 4: Шаблон класса\n";
    std::cout << "5. Выход\n";
}
} // namespace

// <summary>Точка входа в программу. Циклическое меню для пользователя.</summary>
int main() {
  while (true) {
    ShowMenu();
    int choice = ReadIntInRange("Выберите пункт: ", 1, 5);

    switch (choice) {
      case 1:
        Task1();
        break;
      case 2:
        Task2();
        break;
      case 3:
        Task3();
        break;
      case 4:
        Task4();
        break;
      case 5:
        std::cout << "[ИНФО] Завершение программы...\n";
        return 0;
      default:
        std::cout << "[ОШИБКА] Введите число от 1 до 5.\n";
    }
  }
}