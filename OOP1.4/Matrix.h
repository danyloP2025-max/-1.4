#pragma once
#include <iostream>
#include <string>
#include <vector>

class Matrix {
private:
    int rows, cols;
    double** data;

    void allocateMemory(int r, int c);
    void freeMemory();

public:
    // Конструктори та деструктор
    Matrix();
    Matrix(int r, int c);
    Matrix(const Matrix& other);
    ~Matrix();

    // Обов'язкові методи за завданням
    bool Init(int r, int c);
    void Read();
    void Display() const;
    std::string toString() const;

    // Гетери та сетери
    int getRows() const { return rows; }
    int getCols() const { return cols; }
    double getElement(int r, int c) const;
    void setElement(int r, int c, double value);

    // Операції з іншою матрицею
    Matrix add(const Matrix& other) const;
    Matrix subtract(const Matrix& other) const;
    Matrix multiply(const Matrix& other) const;

    // Операції з числом
    Matrix addNum(double num) const;
    Matrix subNum(double num) const;
    Matrix mulNum(double num) const;
    Matrix divNum(double num) const;

    // Порівняння
    bool isEqual(const Matrix& other) const;
    bool isNotEqual(const Matrix& other) const;

    // Перевірка типу матриці
    bool isSquare() const;
    bool isDiagonal() const;
    bool isZero() const;
    bool isIdentity() const;
    bool isSymmetric() const;
    bool isUpperTriangular() const;
    bool isLowerTriangular() const;
};