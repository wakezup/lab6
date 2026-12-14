#include "Rental.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>


/// <summary>Создаёт объект аренды.</summary>
Rental::Rental(const std::string& name) : name_(name) {
  if (name.empty()) {
    throw std::invalid_argument("Название не может быть пустым.");
  }
}

/// <summary>Возвращает название объекта.</summary>
std::string Rental::name() const { return name_; }

/// <summary>Создаёт почасовую аренду.</summary>
HourlyRental::HourlyRental(const std::string& name, double hours,
                           double hourly_rate)
    : Rental(name), hours_(hours), hourly_rate_(hourly_rate) {
  if (hours <= 0.0) {
    throw std::invalid_argument("Количество часов должно быть положительным.");
  }
  if (hourly_rate <= 0.0) {
    throw std::invalid_argument("Почасовая ставка должна быть положительной.");
  }
}

/// <summary>Выводит название, тип и параметры аренды.</summary>
void HourlyRental::Print() const {
  std::cout << "Тип: Почасовая аренда\n"
            << "Название: " << name() << '\n'
            << "Часы: " << hours_ << '\n'
            << "Ставка: " << std::fixed << std::setprecision(2) << hourly_rate_
            << " руб.\n"
            << "Стоимость: " << Value() << " руб.\n";
}

/// <summary>Вычисляет стоимость аренды.</summary>
double HourlyRental::Value() const { return hours_ * hourly_rate_; }

/// <summary>Создаёт посуточную аренду.</summary>
DailyRental::DailyRental(const std::string& name, int days, double daily_rate,
                         double surcharge)
    : Rental(name),
      days_(days),
      daily_rate_(daily_rate),
      surcharge_(surcharge) {
  if (days < 0) {
    throw std::invalid_argument(
        "Количество суток не может быть отрицательным.");
  }
  if (daily_rate <= 0.0) {
    throw std::invalid_argument("Суточная ставка должна быть положительной.");
  }
  if (surcharge < 0.0) {
    throw std::invalid_argument("Сбор не может быть отрицательным.");
  }
}

/// <summary>Выводит название, тип и параметры аренды.</summary>
void DailyRental::Print() const {
  std::cout << "Тип: Посуточная аренда\n"
            << "Название: " << name() << '\n'
            << "Сутки: " << days_ << '\n'
            << "Ставка: " << std::fixed << std::setprecision(2) << daily_rate_
            << " руб.\n"
            << "Сбор: " << surcharge_ << " руб.\n"
            << "Стоимость: " << Value() << " руб.\n";
}

/// <summary>Вычисляет стоимость аренды.</summary>
double DailyRental::Value() const { return days_ * daily_rate_ + surcharge_; }

/// <summary>Создаёт долгосрочную аренду со скидкой.</summary>
LongTermRental::LongTermRental(const std::string& name, int days,
                               double daily_rate, double discount_percent)
    : Rental(name),
      days_(days),
      daily_rate_(daily_rate),
      discount_percent_(discount_percent) {
  if (days < 0) {
    throw std::invalid_argument(
        "Количество суток не может быть отрицательным.");
  }
  if (daily_rate <= 0.0) {
    throw std::invalid_argument("Суточная ставка должна быть положительной.");
  }
  if (discount_percent < 0.0 || discount_percent > 100.0) {
    throw std::invalid_argument(
        "Скидка должна быть в диапазоне от 0 до 100 процентов.");
  }
}

/// <summary>Выводит название, тип и параметры аренды.</summary>
void LongTermRental::Print() const {
  std::cout << "Тип: Долгосрочная аренда\n"
            << "Название: " << name() << '\n'
            << "Сутки: " << days_ << '\n'
            << "Ставка: " << std::fixed << std::setprecision(2) << daily_rate_
            << " руб.\n"
            << "Скидка: " << discount_percent_ << "%\n"
            << "Стоимость: " << Value() << " руб.\n";
}

/// <summary>Вычисляет стоимость аренды со скидкой.</summary>
double LongTermRental::Value() const {
  return days_ * daily_rate_ * (1.0 - discount_percent_ / 100.0);
}