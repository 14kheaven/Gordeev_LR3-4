#include "Gordeev_LR3-4_Methods.h"
#include <iostream>
#include <limits>
#include <string> 

std::vector<Matrix> matrixVector; 

bool isValidInt(const std::string& str) {
    if (str.empty()) return false;
    size_t start = 0;
    if (str[0] == '-' || str[0] == '+') {
        start = 1;
    }
    for (size_t i = start; i < str.length(); ++i) {
        if (!isdigit(str[i])) {
            return false;
        }
    }
    // Дополнительная проверка на переполнение
    try {
        std::stoi(str);
        return true;
    } catch (const std::out_of_range& oor) {
        return false;
    } catch (const std::invalid_argument& ia) {
        return false; 
    }
}

bool isValidDouble(const std::string& str) {
    if (str.empty()) return false;
    bool dotFound = false;
    size_t start = 0;
    if (str[0] == '-' || str[0] == '+') {
        start = 1;
    }
    for (size_t i = start; i < str.length(); ++i) {
        if (!isdigit(str[i])) {
            if (str[i] == '.' && !dotFound) {
                dotFound = true;
            } else {
                return false;
            }
        }
    }
    // Дополнительная проверка на переполнение
    try {
        std::stod(str);
        return true;
    } catch (const std::out_of_range& oor) {
        return false;
    } catch (const std::invalid_argument& ia) {
        return false; 
    }
}

int getIntInput(const std::string& prompt) {
    std::string input_str;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input_str); // Используем getline для чтения всей строки
        if (isValidInt(input_str)) {
            return std::stoi(input_str);
        } else {
            std::cout << "Error: Invalid input. Please enter a whole number.\n";
        }
    }
}

double getDoubleInput(const std::string& prompt) {
    std::string input_str;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input_str);
        if (isValidDouble(input_str)) {
            return std::stod(input_str);
        } else {
            std::cout << "Error: Invalid input. Please enter a number.\n";
        }
    }
}


void displayAllMatrices() {
    if (matrixVector.empty()) {
        std::cout << "There are no matrices to display.\n";
        return;
    }
    for (size_t i = 0; i < matrixVector.size(); ++i) {
        std::cout << "Matrix #" << i + 1 << ":\n" << matrixVector[i] << std::endl;
    }
}

void demonstrateConstructors() {
    std::cout << "\n--- Constructors demonstration ---\n";

    // Очищаем вектор для новой демонстрации
    matrixVector.clear();

    // Конструктор по умолчанию
    std::cout << "1. Default constructor (empty matrix):\n";
    Matrix m_default;
    std::cout << m_default << std::endl;
    matrixVector.push_back(m_default);

    // Параметризованный конструктор (с размерами, заполненная нулями)
    std::cout << "2. Parameterized constructor (3x2, zeros):\n";
    Matrix m_param(3, 2);
    std::cout << m_param << std::endl;
    matrixVector.push_back(m_param);

    // Конструктор для квадратной матрицы
    std::cout << "3. Constructor for a square matrix (2x2, zeros):\n";
    Matrix m_square(2);
    std::cout << m_square << std::endl;
    matrixVector.push_back(m_square);

    // Конструктор копирования
    std::cout << "4. Copy constructor (copy of m_param):\n";
    Matrix m_copy = m_param;
    std::cout << m_copy << std::endl;
    matrixVector.push_back(m_copy);

    // Конструктор преобразования (из std::vector<std::vector<double>>)
    std::cout << "5. Conversion constructor (from {{1,2},{3,4}}):\n";
    std::vector<std::vector<double>> source_data = {{1.0, 2.0}, {3.0, 4.0}};
    Matrix m_convert(source_data);
    std::cout << m_convert << std::endl;
    matrixVector.push_back(m_convert);

    // Делегирующий конструктор (с размерами и начальным значением)
    std::cout << "6. Delegating constructor (2x3, filled with 7.7):\n";
    Matrix m_delegate(2, 3, 7.7);
    std::cout << m_delegate << std::endl;
    matrixVector.push_back(m_delegate);

    std::cout << "All created matrices are added to the global vector.\n";
}

void demonstrateMatrixMethods() {
    std::cout << "\n--- Demonstration of Matrix methods and operations ---\n";
    if (matrixVector.empty()) {
        std::cout << "The matrix vector is empty. First, create the matrices (menu item 1).\n";
        return;
    }

    displayAllMatrices();
    int index1 = getIntInput("Select the number of the first matrix (1-" + std::to_string(matrixVector.size()) + "): ") - 1;

    if (index1 < 0 || index1 >= matrixVector.size()) {
        std::cout << "The matrix number is incorrect.\n";
        return;
    }

    Matrix matrix1 = matrixVector[index1]; // Создаем копию для демонстрации, чтобы не менять оригиналы в векторе сразу

    std::cout << "\nThe Matrix is selected #" << index1 + 1 << ":\n" << matrix1 << std::endl;

    try {
        // Методы get/set
        std::cout << "Number of rows: " << matrix1.getRows() << ", cols: " << matrix1.getCols() << std::endl;
        if (matrix1.getRows() > 0 && matrix1.getCols() > 0) {
            std::cout << "Element (0,0): " << matrix1.getElement(0, 0) << std::endl;
            matrix1.setElement(0, 0, 99.9);
            std::cout << "Element (0,0) after set: " << matrix1.getElement(0, 0) << std::endl;
        }

        // Вычисление дискриминанта (детерминанта)
        if (matrix1.getRows() == matrix1.getCols() && matrix1.getRows() > 0) {
            std::cout << "The determinant of the matrix:\n" << matrix1.determinant() << std::endl;
        } else {
            std::cout << "The determinant can only be calculated for a square matrix.\n";
        }

        // Транспонирование
        std::cout << "The transposed matrix:\n" << matrix1.transpose() << std::endl;

        // Инкремент/Декремент
        std::cout << "Prefix increment (++matrix):\n" << (++matrix1) << std::endl;
        std::cout << "Postfix increment (matrix++): (will show the old value)\n" << (matrix1++) << std::endl;
        std::cout << "Matrix after postfix increment:\n" << matrix1 << std::endl;
        std::cout << "Prefix decrement (--matrix):\n" << (--matrix1) << std::endl;
        std::cout << "Postfix decrement (matrix--): (will show the old value)\n" << (matrix1--) << std::endl;
        std::cout << "Matrix after postfix decrement:\n" << matrix1 << std::endl;

        // Индексирование
        if (matrix1.getRows() > 0 && matrix1.getCols() > 0) {
            std::cout << "Accessing element (0,0) using the operator (): " << matrix1(0, 0) << std::endl;
            matrix1(0, 0) = 123.45;
            std::cout << "Element (0,0) after changing through the () operator: " << matrix1(0, 0) << std::endl;
            std::cout << "Матрица после изменения:\n" << matrix1 << std::endl;
        }


        // Операции между двумя матрицами
        if (matrixVector.size() >= 2) {
            int index2 = getIntInput("Select the second matrix number for binary operations (1-" + std::to_string(matrixVector.size()) + ", не " + std::to_string(index1 + 1) + "): ") - 1;
            if (index2 < 0 || index2 >= matrixVector.size() || index2 == index1) {
                std::cout << "The second matrix number is incorrect, or the same matrix is selected.\n";
                return;
            }
            Matrix matrix2 = matrixVector[index2]; // Копия второй матрицы
            std::cout << "\nThe Matrix is selected #" << index2 + 1 << ":\n" << matrix2 << std::endl;

            // Сравнение по дискриминанту
            if (matrix1.getRows() == matrix1.getCols() && matrix2.getRows() == matrix2.getCols()) {
                 std::cout << "Matrix 1 == Matrix 2 (by discriminant): " << (matrix1 == matrix2 ? "true" : "false") << std::endl;
            } else {
                std::cout << "Discriminant comparison is only possible for square matrices.\n";
            }


            // Сложение
            if (matrix1.getRows() == matrix2.getRows() && matrix1.getCols() == matrix2.getCols()) {
                std::cout << "Matrix 1 + Matrix 2:\n" << (matrix1 + matrix2) << std::endl;
            } else {
                std::cout << "The matrices must be the same size for addition.\n";
            }

            // Вычитание
            if (matrix1.getRows() == matrix2.getRows() && matrix1.getCols() == matrix2.getCols()) {
                std::cout << "Matrix 1 - Matrix 2:\n" << (matrix1 - matrix2) << std::endl;
            } else {
                std::cout << "The matrices must be the same size for subtraction.\n";
            }

            // Умножение
            if (matrix1.getCols() == matrix2.getRows()) {
                std::cout << "Matrix 1 * Matrix 2:\n" << (matrix1 * matrix2) << std::endl;
            } else {
                std::cout << "The number of columns in the first matrix must be equal to the number of rows in the second matrix for multiplication.\n";
            }

            // Присваивание
            Matrix matrix_assigned;
            matrix_assigned = matrix1;
            std::cout << "Matrix obtained by the assignment operator (=) from Matrix 1:\n" << matrix_assigned << std::endl;

        } else {
            std::cout << "To demonstrate binary operations, you need to create at least two matrices.\n";
        }

    } catch (const std::exception& e) {
        std::cerr << "An error occurred during the demo: " << e.what() << std::endl;
    }
}

Matrix sumOfMatrices(const std::vector<Matrix>& matrices) {
    if (matrices.empty()) {
        std::cout << "The matrix vector for summation is empty. An empty matrix is returned.\n";
        return Matrix(); // Возвращаем пустую матрицу
    }

    Matrix sum_result = matrices[0]; // Начинаем с первой матрицы
    for (size_t i = 1; i < matrices.size(); ++i) {
        try {
            sum_result = sum_result + matrices[i];
        } catch (const std::invalid_argument& e) {
            std::cerr << "Error when summing the matrix #" << i + 1 << ": " << e.what() << ". Skip this matrix.\n";
        }
    }
    return sum_result;
}