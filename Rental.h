#ifndef C_PLUS_PLUS_6_RENTAL_H_
#define C_PLUS_PLUS_6_RENTAL_H_

#include <string>


/// <summary>Базовый объект аренды.</summary>
class Rental {
 public:
  /// <summary>Создаёт объект аренды.</summary>
  /// <param name="name">Непустое название объекта.</param>
  explicit Rental(const std::string& name);

  /// <summary>Уничтожает объект аренды.</summary>
  virtual ~Rental() = default;

  /// <summary>Возвращает название объекта.</summary>
  /// <returns>Название объекта аренды.</returns>
  std::string name() const;

  /// <summary>Выводит данные объекта аренды.</summary>
  virtual void Print() const = 0;

  /// <summary>Вычисляет значение объекта аренды.</summary>
  /// <returns>Вычисленное значение объекта.</returns>
  virtual double Value() const = 0;

 private:
  std::string name_;
};

/// <summary>Аренда с почасовой оплатой.</summary>
class HourlyRental : public Rental {
 public:
  /// <summary>Создаёт почасовую аренду.</summary>
  /// <param name="name">Название объекта.</param>
  /// <param name="hours">Количество часов.</param>
  /// <param name="hourly_rate">Почасовая ставка.</param>
  HourlyRental(const std::string& name, double hours, double hourly_rate);

  /// <summary>Выводит название, тип и параметры аренды.</summary>
  void Print() const override;

  /// <summary>Вычисляет стоимость аренды.</summary>
  /// <returns>Произведение количества часов и почасовой ставки.</returns>
  double Value() const override;

 private:
  double hours_;
  double hourly_rate_;
};

/// <summary>Аренда с посуточной оплатой и дополнительным сбором.</summary>
class DailyRental : public Rental {
 public:
  /// <summary>Создаёт посуточную аренду.</summary>
  /// <param name="name">Название объекта.</param>
  /// <param name="days">Количество суток.</param>
  /// <param name="daily_rate">Суточная ставка.</param>
  /// <param name="surcharge">Дополнительный сбор.</param>
  DailyRental(const std::string& name, int days, double daily_rate,
              double surcharge);

  /// <summary>Выводит название, тип и параметры аренды.</summary>
  void Print() const override;

  /// <summary>Вычисляет стоимость аренды.</summary>
  /// <returns>Произведение суток и суточной ставки плюс сбор.</returns>
  double Value() const override;

 private:
  int days_;
  double daily_rate_;
  double surcharge_;
};

/// <summary>Долгосрочная аренда со скидкой.</summary>
class LongTermRental : public Rental {
 public:
  /// <summary>Создаёт долгосрочную аренду со скидкой.</summary>
  /// <param name="name">Название объекта.</param>
  /// <param name="days">Количество суток.</param>
  /// <param name="daily_rate">Суточная ставка.</param>
  /// <param name="discount_percent">Скидка от 0 до 100 процентов.</param>
  LongTermRental(const std::string& name, int days, double daily_rate,
                 double discount_percent);

  /// <summary>Выводит название, тип и параметры аренды.</summary>
  void Print() const override;

  /// <summary>Вычисляет стоимость аренды со скидкой.</summary>
  /// <returns>Стоимость до скидки, уменьшенная на заданный процент.</returns>
  double Value() const override;

 private:
  int days_;
  double daily_rate_;
  double discount_percent_;
};

#endif  // C_PLUS_PLUS_6_RENTAL_H_
