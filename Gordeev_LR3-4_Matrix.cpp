#include "Gordeev_LR3-4_Matrix.h"
#include <stdexcept> // Для обработки исключений
#include <cmath>

//Конструктор по умолчанию
Matrix::Matrix() : rows(0), cols(0) {}

//Параметризованный конструктор
Matrix::Matrix(int rows, int cols) : rows(rows), cols(cols) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("The dimensions of the matrix must be positive.");
    }
    data.resize(rows, std::vector<double>(cols, 0.0));
}
//Конструктор для квадратной матрицы
Matrix::Matrix(int size) : Matrix(size, size) {}

// Конструктор копирования
Matrix::Matrix(const Matrix& other) : rows(other.rows), cols(other.cols), data(other.data) {}

// Конструктор преобразования
Matrix::Matrix(std::vector<std::vector<double>> source) : rows(source.size()), cols(source.empty() ? 0 : source[0].size()), data(source) {
    // Проверка на корректность размеров
    if (rows > 0) {
        for (const auto& row : source) {
            if (row.size() != cols) {
                throw std::invalid_argument("Incorrect matrix dimensions");
            }
        }
    }
}


// Методы get
double Matrix::getElement(int row, int col) const {
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        throw std::out_of_range("The index goes beyond the bounds of the matrix.");
    }
    return data[row][col];
}

// Методы set
void Matrix::setRows(int rows) {
    if (rows <= 0) {
        throw std::invalid_argument("The number of rows must be positive.");
    }
    this->rows = rows;
    data.resize(rows);
}

void Matrix::setCols(int cols) {
    if (cols <= 0) {
        throw std::invalid_argument("The number of columns must be positive.");
    }
    this->cols = cols;
    for (auto& row : data) {
        row.resize(cols);
    }
}

void Matrix::setElement(int row, int col, double value) {
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        throw std::out_of_range("The index goes beyond the bounds of the matrix.");
    }
    data[row][col] = value;
}


// Дружественный метод вывода
std::ostream& operator<<(std::ostream& os, const Matrix& matrix) {
    for (int i = 0; i < matrix.rows; ++i) {
        for (int j = 0; j < matrix.cols; ++j) {
            os << matrix.data[i][j] << " ";
        }
        os << std::endl;
    }
    return os;
}

// Дружественный метод ввода
std::istream& operator>>(std::istream& is, Matrix& matrix) {
    for (int i = 0; i < matrix.rows; ++i) {
        for (int j = 0; j < matrix.cols; ++j) {
            is >> matrix.data[i][j];
        }
    }
    return is;
}


double Matrix::determinant() const {
    if (rows != cols) {
        throw std::runtime_error("The determinant can only be calculated for a square matrix.");
    }

    if (rows == 1) {
        return data[0][0];
    }

    if (rows == 2) {
        return data[0][0] * data[1][1] - data[0][1] * data[1][0];
    }

    double det = 0;
    for (int i = 0; i < cols; ++i) {
        // Создаем минор (n-1)x(n-1)
        Matrix submatrix(rows - 1, cols - 1);
        
        // Заполняем минор, исключая первую строку и i-й столбец
        for (int j = 1; j < rows; ++j) {
            int sub_col = 0;
            for (int k = 0; k < cols; ++k) {
                if (k != i) {
                    submatrix.data[j - 1][sub_col] = data[j][k];
                    sub_col++;
                }
            }
        }
        
        // Рекурсивно вычисляем определитель минора
        double sub_det = submatrix.determinant();
        det += data[0][i] * pow(-1, i) * sub_det;
    }
    return det;
}

// Транспонирование матрицы
Matrix Matrix::transpose() const {
    Matrix result(cols, rows);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            result.data[j][i] = data[i][j];
        }
    }
    return result;
}

// Перегрузка оператора ==
bool Matrix::operator==(const Matrix& other) const {
    return this->determinant() == other.determinant();
}

// Перегрузка оператора +
Matrix Matrix::operator+(const Matrix& other) const {
    if (rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("The matrices must have the same dimensions for addition.");
    }
    Matrix result(rows, cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            result.data[i][j] = data[i][j] + other.data[i][j];
        }
    }
    return result;
}

// Перегрузка оператора -
Matrix Matrix::operator-(const Matrix& other) const {
    if (rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("The matrices must have the same dimensions for subtraction.");
    }
    Matrix result(rows, cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            result.data[i][j] = data[i][j] - other.data[i][j];
        }
    }
    return result;
}

// Перегрузка оператора *
Matrix Matrix::operator*(const Matrix& other) const {
    if (cols != other.rows) {
        throw std::invalid_argument("The number of columns in the first matrix must be equal to the number of rows in the second matrix for multiplication.");
    }
    Matrix result(rows, other.cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < other.cols; ++j) {
            for (int k = 0; k < cols; ++k) {
                result.data[i][j] += data[i][k] * other.data[k][j];
            }
        }
    }
    return result;
}

// Перегрузка оператора присваивания
Matrix& Matrix::operator=(const Matrix& other) {
    if (this == &other) {
        return *this;
    }
    rows = other.rows;
    cols = other.cols;
    data = other.data;
    return *this;
}


// Префиксный инкремент
Matrix& Matrix::operator++() {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            ++data[i][j];
        }
    }
    return *this;
}

// Постфиксный инкремент
Matrix Matrix::operator++(int) {
    Matrix temp = *this;
    ++(*this);
    return temp;
}

// Префиксный декремент
Matrix& Matrix::operator--() {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            --data[i][j];
        }
    }
    return *this;
}

// Постфиксный декремент
Matrix Matrix::operator--(int) {
    Matrix temp = *this;
    --(*this);
    return temp;
}

// Индексирование (неконстантный вариант)
double& Matrix::operator()(int row, int col) {
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        throw std::out_of_range("Index is out of range");
    }
    return data[row][col];
}

// Индексирование (константный вариант)
double Matrix::operator()(int row, int col) const {
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        throw std::out_of_range("Index is out of range.");
    }
    return data[row][col];
}

// Деструктор
Matrix::~Matrix() {}