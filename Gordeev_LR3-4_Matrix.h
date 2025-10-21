#ifndef GORDEEV_LR3_4_MATRIX_H
#define GORDEEV_LR3_4_MATRIX_H

#include <iostream>
#include <vector>

class Matrix {
private:
    int rows;
    int cols;
    std::vector<std::vector<double>> data;

public:
    // Конструкторы
    Matrix();  // По умолчанию
    Matrix(int rows, int cols); // Параметризованный
    Matrix(int size);
    Matrix(const Matrix& other); // Копирования
    Matrix(std::vector<std::vector<double>> source); // Преобразования

    // Делегарующий конструктор
    Matrix(int rows, int cols, double initialValue) : Matrix(rows, cols) {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                data[i][j] = initialValue;
            }
        }
    }


    // Методы get
    int getRows() const { return rows; }
    int getCols() const { return cols; }
    double getElement(int row, int col) const;

    // Методы set
    void setRows(int rows);
    void setCols(int cols);
    void setElement(int row, int col, double value);

    // Дружественные методы
    friend std::ostream& operator<<(std::ostream& os, const Matrix& matrix);
    friend std::istream& operator>>(std::istream& is, Matrix& matrix);

    // Специфические методы
    double determinant() const;
    Matrix transpose() const;

    // Перегруженные операции
    bool operator==(const Matrix& other) const; // Сравнение по дискриминанту
    Matrix operator+(const Matrix& other) const;  // Сложение
    Matrix operator-(const Matrix& other) const;  // Вычитание
    Matrix operator*(const Matrix& other) const;  // Умножение
    Matrix& operator=(const Matrix& other);    // Присваивание

    Matrix& operator++();    // Префиксный инкремент
    Matrix operator++(int);   // Постфиксный инкремент
    Matrix& operator--();    // Префиксный декремент
    Matrix operator--(int);   // Постфиксный декремент

    double& operator()(int row, int col);  // Индексирование
    double operator()(int row, int col) const; //Константная перегрузка

    // Деструктор
    ~Matrix();
};

#endif
