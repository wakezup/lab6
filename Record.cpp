#include "Record.h"


/// <summary>Создаёт запись.</summary>
/// <param name="id">Идентификатор записи.</param>
/// <param name="name">Название записи.</param>
Record::Record(int id, const std::string& name) : id_(id), name_(name) {}

/// <summary>Возвращает идентификатор записи.</summary>
/// <returns>Идентификатор записи.</returns>
int Record::id() const {return id_; }

/// <summary>Возвращает название записи.</summary>
/// <returns>Название записи.</returns>
const std::string& Record::name() const {return name_; }

/// <summary>Сравнивает записи по идентификатору.</summary>
/// <param name="other">Запись для сравнения.</param>
/// <returns>true, если идентификатор этой записи меньше.</returns>
bool Record::operator<(const Record& other) const {
  return this->id_ < other.id_;
}

/// <summary>Сравнивает записи по идентификатору.</summary>
/// <param name="other">Запись для сравнения.</param>
/// <returns>true, если идентификатор этой записи меньше.</returns>
bool Record::operator>(const Record& other) const {
  return this->id_ > other.id_;
}

/// <summary>Проверяет равенство записей по идентификатору.</summary>
/// <param name="other">Запись для сравнения.</param>
/// <returns>true, если идентификаторы совпадают.</returns>
bool Record::operator==(const Record& other) const {
  return this->id_ == other.id_;
}

/// <summary>Выводит идентификатор и название записи.</summary>
/// <param name="output">Поток вывода.</param>
/// <param name="record">Запись для вывода.</param>
/// <returns>Поток вывода.</returns>
std::ostream& operator<<(std::ostream& output, const Record& record) {
  output << "{id: " << record.id_ << ", name: " << record.name_ << "}";
  return output;
}
