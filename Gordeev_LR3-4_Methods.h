#ifndef GORDEEV_LR3_4_METHODS_H
#define GORDEEV_LR3_4_METHODS_H

#include "Gordeev_LR3-4_Matrix.h"
#include <vector>
#include <limits> // Для numeric_limits

// Глобальный вектор объектов класса
extern std::vector<Matrix> matrixVector;

// Функции проверки корректности входных данных
bool isValidInt(const std::string& str);
bool isValidDouble(const std::string& str);

// Функции ввода числовых и текстовых данных с использованием функции контроля корректности вводимых данных
int getIntInput(const std::string& prompt);
double getDoubleInput(const std::string& prompt);

// Метод отображения всех объектов класса
void displayAllMatrices();

// Методы, демонстрирующие функциональность всех конструкторов класса
void demonstrateConstructors();

// Методы, демонстрирующие функциональность всех методов объектов класса, указанных в задании Вашего варианта
void demonstrateMatrixMethods();

// Функция, вычисляющая сумму произвольного массива матриц
Matrix sumOfMatrices(const std::vector<Matrix>& matrices);

#endif
