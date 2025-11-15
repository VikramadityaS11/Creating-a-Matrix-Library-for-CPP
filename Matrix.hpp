//
//  Matrix.hpp
//  Matrix
//
//  Created by Vikramaditya Sharma on 12/11/25.
//
#pragma once
#include <iostream>

class Matrix{
    size_t rows, cols;
    double** data; // a pointer to a pointer
    
public:
    Matrix();
    Matrix(size_t rows, size_t cols, double val = 0.0);
    Matrix(const Matrix& other);
    Matrix(Matrix&& other) noexcept;
    ~Matrix();
    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const;
    Matrix operator*(double scalar) const;
    bool operator==(const Matrix& other) const;
    double operator()(size_t r,size_t c);
    Matrix transpose() const;

    
    friend std::ostream& operator<<(std::ostream& cout,const Matrix& matrix);
    friend std::istream& operator>>(std::istream& in, Matrix& matrix);

    
};
