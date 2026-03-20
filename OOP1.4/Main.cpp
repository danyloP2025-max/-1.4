#include "Matrix.h"
#include <sstream>
#include <iomanip>
#include <cmath>

void Matrix::allocateMemory(int r, int c) {
    rows = r; cols = c;
    data = new double* [rows];
    for (int i = 0; i < rows; ++i) {
        data[i] = new double[cols] {0.0};
    }
}

void Matrix::freeMemory() {
    if (data != nullptr) {
        for (int i = 0; i < rows; ++i) delete[] data[i];
        delete[] data;
        data = nullptr;
    }
}

Matrix::Matrix() : rows(0), cols(0), data(nullptr) {}

Matrix::Matrix(int r, int c) { Init(r, c); }

Matrix::Matrix(const Matrix& other) {
    Init(other.rows, other.cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            data[i][j] = other.data[i][j];
}

Matrix::~Matrix() { freeMemory(); }

bool Matrix::Init(int r, int c) {
    if (r <= 0 || c <= 0) return false;
    freeMemory();
    allocateMemory(r, c);
    return true;
}

void Matrix::Read() {
    std::cout << "Введіть елементи матриці (" << rows << "x" << cols << "):\n";
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            std::cin >> data[i][j];
}

void Matrix::Display() const {
    std::cout << toString() << std::endl;
}

std::string Matrix::toString() const {
    if (!data) return "Матриця порожня";
    std::stringstream ss;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            ss << std::setw(8) << data[i][j] << " ";
        ss << "\n";
    }
    return ss.str();
}

double Matrix::getElement(int r, int c) const {
    return (r >= 0 && r < rows && c >= 0 && c < cols) ? data[r][c] : 0;
}

void Matrix::setElement(int r, int c, double value) {
    if (r >= 0 && r < rows && c >= 0 && c < cols) data[r][c] = value;
}

// Арифметика (приклад додавання)
Matrix Matrix::add(const Matrix& other) const {
    if (rows != other.rows || cols != other.cols) return Matrix();
    Matrix res(rows, cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            res.data[i][j] = data[i][j] + other.data[i][j];
    return res;
}

Matrix Matrix::mulNum(double num) const {
    Matrix res(rows, cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            res.data[i][j] = data[i][j] * num;
    return res;
}

// Перевірки типу
bool Matrix::isSquare() const { return rows == cols && rows > 0; }

bool Matrix::isZero() const {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (std::abs(data[i][j]) > 1e-9) return false;
    return true;
}

bool Matrix::isDiagonal() const {
    if (!isSquare()) return false;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (i != j && std::abs(data[i][j]) > 1e-9) return false;
    return true;
}

bool Matrix::isSymmetric() const {
    if (!isSquare()) return false;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (std::abs(data[i][j] - data[j][i]) > 1e-9) return false;
    return true;
}
// Інші методи (subtract, multiply, divNum, тощо) реалізуються за аналогією