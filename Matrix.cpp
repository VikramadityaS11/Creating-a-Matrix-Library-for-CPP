//
//  Matrix.cpp
//  Matrix
//
//  Created by Vikramaditya Sharma on 12/11/25.
//

#include "Matrix.hpp"
#include <iostream>

Matrix::Matrix() : rows(0), cols(0), data(nullptr){
    std::cout << "Default ctor\n";
}

Matrix::~Matrix(){
    if(data){
        for(size_t i=0;i<rows;i++){
            delete[] data[i];
        }
        delete[] data;
    }
}

Matrix::Matrix(size_t r, size_t c, double val) : rows(r), cols(c){
    std::cout<<"Param ctor"<<'\n';
    data = new double*[rows]; // pointers for rows
    for(size_t i=0;i<rows;i++){
        data[i] = new double[cols]; //allocating space for columns
        for(size_t j=0;j<cols;j++){
            data[i][j] = val;
        }
    }
}

Matrix::Matrix(const Matrix& other): rows(other.rows), cols(other.cols){
    std::cout<<"Copy ctor"<<'\n';
    if(other.data){
        data = new double*[rows];
        for(size_t i=0;i<rows;i++){
            data[i] = new double[cols];
            for(size_t j=0;j<cols;j++){
                data[i][j] = other.data[i][j];
            }
        }
    } else {
        data = nullptr;
    }
}

Matrix::Matrix(Matrix&& other) noexcept : rows(other.rows), cols(other.cols), data(other.data){
    std::cout<<"Move constructor"<<'\n';
    other.rows = 0;
    other.cols= 0;
    other.data=nullptr;
}

std::istream& operator>>(std::istream& in, Matrix& matrix){
    size_t r,c;
    std::cout<<"Enter Rows and Columns: ";
    in >> r >> c;
    
    if(matrix.data){
        for(size_t i=0;i<matrix.rows;i++){
            delete[] matrix.data[i];
        }
        delete[] matrix.data;
    }
    
    matrix.rows = r;
    matrix.cols = c;
    matrix.data = new double*[r];
    
    for(size_t i=0;i<matrix.rows;i++){
        matrix.data[i] = new double[i];
    }
    
    std::cout << "Enter elements (" << r * c << " values):\n";

    for(size_t i=0;i<matrix.rows;i++){
        for(size_t j=0;j<matrix.cols;j++){
            in >> matrix.data[i][j];
        }
    }
    return in;
}

Matrix Matrix::operator+(const Matrix& other) const{
    if(rows != other.rows || cols != other.cols){
        throw std::invalid_argument("Matrix dimensions must match for addition.");
    }
    
    Matrix result(rows,cols);
    for(size_t i=0;i<rows;i++){
        for(size_t j=0;j<cols;j++){
            result.data[i][j] = data[i][j] + other.data[i][j];
        }
    }
    return result;
}

Matrix Matrix::operator-(const Matrix& other) const {
    if(rows != other.rows || cols != other.cols){
        std::invalid_argument("Matrix dimensions must match for subtraction");
    }
    Matrix result(rows,cols);
    for(size_t i=0;i<rows;i++){
        for(size_t j =0;j<cols;j++){
            result.data[i][j] = data[i][j] - other.data[i][j];
        }
    }
    return result;
}

Matrix Matrix::operator*(const Matrix& other) const {
    if(cols != other.rows){
        throw std::invalid_argument("Matrix dimensions must match for matrix multiplication");
    }
    
    Matrix result(rows,other.cols);
    
    for(size_t k = 0;k<rows;k++){
        for(size_t j = 0;j<other.cols;j++){
            for(size_t i = 0;i<cols;i++){
                result.data[k][j] += data[k][i] * other.data[i][j];
            }
        }
    }
    return result;
}


Matrix Matrix::operator*(double scalar) const{
    Matrix result(rows,cols);
    for(size_t i=0;i<rows;i++){
        for(size_t j=0;j<cols;j++){
            result.data[i][j] = data[i][j] * scalar;
        }
    }
    return result;
}


bool Matrix::operator==(const Matrix& other) const {
        if (rows != other.rows || cols != other.cols){
            return false;
        }
        
        for(size_t i=0;i<rows;i++){
            for(size_t j=0;j<cols;j++){
                if(data[i][j] != other.data[i][j]){
                    return false;
                }
            }
        }
        return true;
}

double Matrix::operator()(size_t r,size_t c){
    if(r >= rows || c>= cols){
        throw std::invalid_argument("Out of order");
    }
    return data[r][c];
}

Matrix Matrix::transpose() const{
    Matrix result(rows,cols);
    for(size_t i=0;i<rows;i++){
        for(size_t j=0;j<cols;j++){
            result.data[j][i] = data[i][j];
        }
    }
    return result;
}

std::ostream& operator<<(std::ostream& cout,const Matrix& matrix){
    for(int i=0;i<matrix.rows;i++){
        for(int j=0;j<matrix.cols;j++){
            cout<<matrix.data[i][j] << " ";
        }
        cout << '\n';
    }
    return cout;
}

