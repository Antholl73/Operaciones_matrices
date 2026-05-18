#include "Matrix.hpp"
#include <assert.h>
#include <sys/types.h>
using namespace std;
typedef unsigned long ulong;

Matrix::Iterator::Iterator(const Matrix &matrix, ulong row, ulong col)
    : matrix_(matrix), r_(row), c_(col) {}

int Matrix::Iterator::operator*() const {
  return *(*(matrix_.data_ + r_) + c_);
}

Matrix::Iterator &Matrix::Iterator::operator++() {
  c_++;
  if (c_ >= matrix_.cols_) {
    c_ = 0;
    r_++;
  }
  return *this;
}

bool Matrix ::Iterator::operator!=(Iterator const &i2) const {
  return (r_ != i2.r_ || c_ != i2.c_);
}

Matrix::Iterator Matrix::begin() const { return Iterator(*this, 0, 0); }
Matrix::Iterator Matrix::end() const { return Iterator(*this, rows_, 0); }

Matrix::Matrix(ulong rows, ulong cols) : rows_(rows), cols_(cols) {
  if (rows_ == 0 || cols_ == 0) {
    rows_ = 0;
    cols_ = 0;
    data_ = nullptr;
  } else {
    data_ = new int *[rows_];
    for (ulong i = 0; i < rows_; i++) {
      *(data_ + i) = new int[cols];
    }
  }
}

Matrix::~Matrix() {
  if (data_ != nullptr) {
    for (ulong i = 0; i < rows_; i++) {
      delete[] *(data_ + i);
    }
    delete[] data_;
  }
}

Matrix::Matrix(const Matrix &m2) : rows_(m2.rows_), cols_(m2.cols_) {
  data_ = new int *[rows_];
  for (ulong i = 0; i < rows_; i++) {
    *(data_ + i) = new int[cols_];
  }

  for (ulong i = 0; i < rows_; i++) {
    for (ulong j = 0; j < cols_; j++) {
      *(*(data_ + i) + j) = *(*(m2.data_ + i) + j);
    }
  }
}

Matrix &Matrix::operator=(const Matrix &m2) {
  if (this == &m2) {
    return *this;
  }
  if (rows_ != m2.rows_ || cols_ != m2.cols_) {
    for (ulong i = 0; i < rows_; i++) {
      delete[] *(data_ + i);
    }
    delete[] data_;

    rows_ = m2.rows_;
    cols_ = m2.cols_;

    data_ = new int *[rows_];
    for (ulong i = 0; i < rows_; i++) {
      *(data_ + i) = new int[cols_];
    }
  }

  for (ulong i = 0; i < rows_; i++) {
    for (ulong j = 0; j < cols_; j++) {
      *(*(data_ + i) + j) = *(*(m2.data_ + i) + j);
    }
  }

  return *this;
}

Matrix Matrix::operator+(const Matrix &m2) {
  assert(rows_ == m2.rows_ && cols_ == m2.cols_);

  Matrix resul(rows_, cols_);

  for (ulong i = 0; i < rows_; i++) {
    for (ulong j = 0; j < cols_; j++) {
      *(*(resul.data_ + i) + j) = *(*(data_ + i) + j) + *(*(m2.data_ + i) + j);
    }
  }
  return resul;
}

Matrix Matrix::operator-(const Matrix &m2) {
  assert(rows_ == m2.rows_ && cols_ == m2.cols_);

  Matrix resul(rows_, cols_);

  for (ulong i = 0; i < rows_; i++) {
    for (ulong j = 0; j < cols_; j++) {
      *(*(resul.data_ + i) + j) = *(*(data_ + i) + j) - *(*(m2.data_ + i) + j);
    }
  }
  return resul;
}

Matrix Matrix::operator*(const Matrix &m2) {
  assert(cols_ == m2.rows_);

  Matrix resul(rows_, m2.cols_);
  for (ulong i = 0; i < rows_; i++) {
    for (ulong j = 0; j < m2.cols_; j++) {
      int suma = 0;
      for (ulong k = 0; k < m2.rows_; k++) {
        suma += *(*(data_ + i) + k) * *(*(m2.data_ + k) + j);
      }
      *(*(resul.data_ + i) + j) = suma;
    }
  }

  return resul;
}

ostream &operator<<(ostream &os, const Matrix &m) {
  for (ulong i = 0; i < m.rows_; i++) {
    for (ulong j = 0; j < m.cols_; j++) {
      os << *(*(m.data_ + i) + j) << " ";
    }
    os << endl;
  }
  return os;
}

istream &operator>>(istream &is, Matrix &m) {
  for (ulong i = 0; i < m.rows_; i++) {
    for (ulong j = 0; j < m.cols_; j++) {
      cout << "[" << i << "][" << j << "]: ";
      is >> *(*(m.data_ + i) + j);
    }
    cout << endl;
  }
  return is;
}
