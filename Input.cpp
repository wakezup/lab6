#include "Input.h"

#include <iostream>
#include <limits>


std::string ReadName() {
  return ReadString("Название объекта: ");
}

std::string ReadString(const std::string& prompt) {
  std::string name;
  while (true) {
    std::cout << "[ВВОД] " << prompt;
    std::getline(std::cin, name);
    if (!name.empty()) {
      return name;
    }
    std::cout << "[ОШИБКА] Строка не может быть пустой.\n";
  }
}

int ReadInt(const std::string& prompt) {
  int value = 0;
  while (true) {
    std::cout << "[ВВОД] " << prompt;
    if (std::cin >> value) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      return value;
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "[ОШИБКА] Введите целое число.\n";
  }
}

double ReadDouble(const std::string& prompt) {
  double value = 0.0;
  while (true) {
    std::cout << "[ВВОД] " << prompt;
    if (std::cin >> value) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      return value;
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "[ОШИБКА] Введите вещественное число.\n";
  }
}

double ReadPositiveDouble(const std::string& prompt) {
  double value = 0.0;
  while (true) {
    std::cout << "[ВВОД] " << prompt;
    if (std::cin >> value && value > 0.0) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      return value;
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "[ОШИБКА] Число должно быть положительным.\n";
  }
}

double ReadNonNegativeDouble(const std::string& prompt) {
  double value = 0.0;
  while (true) {
    std::cout << "[ВВОД] " << prompt;
    if (std::cin >> value && value >= 0.0) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      return value;
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "[ОШИБКА] Число должно быть неотрицательным.\n";
  }
}

double ReadDoubleInRange(const std::string& prompt, double minimum,
                         double maximum) {
  double value = 0.0;
  while (true) {
    std::cout << "[ВВОД] " << prompt;
    if (std::cin >> value && value >= minimum && value <= maximum) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      return value;
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "[ОШИБКА] Введите число от " << minimum << " до " << maximum
              << ".\n";
  }
}

int ReadNonNegativeInt(const std::string& prompt) {
  int value = 0;
  while (true) {
    std::cout << "[ВВОД] " << prompt;
    if (std::cin >> value && value >= 0) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      return value;
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "[ОШИБКА] Введите целое неотрицательное число.\n";
  }
}

int ReadIntInRange(const std::string& prompt, int minimum, int maximum) {
  int value = 0;
  while (true) {
    std::cout << "[ВВОД] " << prompt;
    if (std::cin >> value && value >= minimum && value <= maximum) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      return value;
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "[ОШИБКА] Введите целое число от " << minimum << " до "
              << maximum << ".\n";
  }
}