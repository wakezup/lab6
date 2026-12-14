#ifndef C_PLUS_PLUS_6_RECORD_H_
#define C_PLUS_PLUS_6_RECORD_H_

#include <ostream>
#include <string>


/// <summary>Запись, сравниваемая по идентификатору.</summary>
class Record {
 public:
  /// <summary>Создаёт запись.</summary>
  /// <param name="id">Идентификатор записи.</param>
  /// <param name="name">Название записи.</param>
  Record(int id, const std::string& name);

  /// <summary>Возвращает идентификатор записи.</summary>
  /// <returns>Идентификатор записи.</returns>
  int id() const;

  /// <summary>Возвращает название записи.</summary>
  /// <returns>Название записи.</returns>
  const std::string& name() const;

  /// <summary>Сравнивает записи по идентификатору.</summary>
  /// <param name="other">Запись для сравнения.</param>
  /// <returns>true, если идентификатор этой записи меньше.</returns>
  bool operator<(const Record& other) const;

  /// <summary>Сравнивает записи по идентификатору.</summary>
  /// <param name="other">Запись для сравнения.</param>
  /// <returns>true, если идентификатор этой записи меньше.</returns>
  bool operator>(const Record& other) const;

  /// <summary>Проверяет равенство записей по идентификатору.</summary>
  /// <param name="other">Запись для сравнения.</param>
  /// <returns>true, если идентификаторы совпадают.</returns>
  bool operator==(const Record& other) const;

  /// <summary>Выводит идентификатор и название записи.</summary>
  /// <param name="output">Поток вывода.</param>
  /// <param name="record">Запись для вывода.</param>
  /// <returns>Поток вывода.</returns>
  friend std::ostream& operator<<(std::ostream& output, const Record& record);

 private:
  int id_;
  std::string name_;
};

#endif  // C_PLUS_PLUS_6_RECORD_H_
