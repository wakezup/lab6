#ifndef C_PLUS_PLUS_6_INPUT_H_
#define C_PLUS_PLUS_6_INPUT_H_

#include <string>

#include "Record.h"


/// <summary>Читает непустое название с проверкой ввода.</summary>
/// <returns>Непустое название.</returns>
std::string ReadName();

/// <summary>Читает непустую строку.</summary>
/// <param name="prompt">Приглашение для ввода.</param>
/// <returns>Введённая строка.</returns>
std::string ReadString(const std::string& prompt);

/// <summary>Читает целое число.</summary>
/// <param name="prompt">Приглашение для ввода.</param>
/// <returns>Введённое целое число.</returns>
int ReadInt(const std::string& prompt);

/// <summary>Читает вещественное число.</summary>
/// <param name="prompt">Приглашение для ввода.</param>
/// <returns>Введённое вещественное число.</returns>
double ReadDouble(const std::string& prompt);

/// <summary>Читает положительное вещественное число.</summary>
/// <param name="prompt">Приглашение для ввода.</param>
/// <returns>Положительное вещественное число.</returns>
double ReadPositiveDouble(const std::string& prompt);

/// <summary>Читает неотрицательное вещественное число.</summary>
/// <param name="prompt">Приглашение для ввода.</param>
/// <returns>Неотрицательное вещественное число.</returns>
double ReadNonNegativeDouble(const std::string& prompt);

/// <summary>Читает вещественное число в заданном диапазоне.</summary>
/// <param name="prompt">Приглашение для ввода.</param>
/// <param name="minimum">Минимально допустимое значение.</param>
/// <param name="maximum">Максимально допустимое значение.</param>
/// <returns>Вещественное число из заданного диапазона.</returns>
double ReadDoubleInRange(const std::string& prompt, double minimum,
                         double maximum);

/// <summary>Читает целое неотрицательное число.</summary>
/// <param name="prompt">Приглашение для ввода.</param>
/// <returns>Целое неотрицательное число.</returns>
int ReadNonNegativeInt(const std::string& prompt);

/// <summary>Читает целое число в заданном диапазоне.</summary>
/// <param name="prompt">Приглашение для ввода.</param>
/// <param name="minimum">Минимально допустимое значение.</param>
/// <param name="maximum">Максимально допустимое значение.</param>
/// <returns>Целое число из заданного диапазона.</returns>
int ReadIntInRange(const std::string& prompt, int minimum, int maximum);

#endif  // C_PLUS_PLUS_6_INPUT_H_
