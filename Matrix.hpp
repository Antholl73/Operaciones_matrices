#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <iostream>
using namespace std;
typedef unsigned long ulong;

class Matrix {
private:
  ulong rows_;
  ulong cols_;
  int **data_;

public:
  Matrix(ulong rows = 0, ulong cols = 0);
  ~Matrix();
  Matrix(const Matrix &m2);

  Matrix &operator=(const Matrix &m2);

  Matrix operator+(const Matrix &m2);
  Matrix operator-(const Matrix &m2);
  Matrix operator*(const Matrix &m2);

  class Iterator {
  private:
    const Matrix &matrix_;
    ulong r_;
    ulong c_;

  public:
    Iterator(const Matrix &matrix, ulong row, ulong col);

    int operator*() const;

    Iterator &operator++();

    bool operator!=(const Iterator &i2) const;
  };

  friend ostream &operator<<(ostream &os, const Matrix &m);
  friend istream &operator>>(istream &is, Matrix &m);

  Iterator begin() const;
  Iterator end() const;
};

#endif // !MATRIX_HPP
