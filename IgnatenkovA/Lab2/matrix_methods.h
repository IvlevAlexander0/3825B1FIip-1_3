#pragma once

#include <stdexcept>
#include <utility>

template <class T>
TVector<T>::TVector(int s, int si) : Size(s), StartIndex(si), pVector(nullptr) {
    if (s < 0 || s > MAX_VECTOR_SIZE || si < 0 || si > s) {
        throw std::invalid_argument("Invalid vector size or start index");
    }
    int count = Size - StartIndex;
    if (count > 0) {
        pVector = new T[count]{};
    }
}

template <class T>
TVector<T>::TVector(const TVector& v) : TVector(v.Size, v.StartIndex) {
    int count = Size - StartIndex;
    for (int i = 0; i < count; ++i) {
        pVector[i] = v.pVector[i];
    }
}

template <class T>
TVector<T>::~TVector() {
    delete[] pVector;
}

template <class T>
T& TVector<T>::operator[](int pos) {
    if (pos < StartIndex || pos >= Size) {
        throw std::out_of_range("Vector index out of range");
    }
    return pVector[pos - StartIndex];
}

template <class T>
const T& TVector<T>::operator[](int pos) const {
    if (pos < StartIndex || pos >= Size) {
        throw std::out_of_range("Vector index out of range");
    }
    return pVector[pos - StartIndex];
}

template <class T>
bool TVector<T>::operator==(const TVector& v) const {
    if (Size != v.Size || StartIndex != v.StartIndex) {
        return false;
    }
    int count = Size - StartIndex;
    for (int i = 0; i < count; ++i) {
        if (pVector[i] != v.pVector[i]) {
            return false;
        }
    }
    return true;
}

template <class T>
bool TVector<T>::operator!=(const TVector& v) const {
    return !(*this == v);
}

template <class T>
TVector<T>& TVector<T>::operator=(const TVector& v) {
    if (this == &v) {
        return *this;
    }

    TVector copy(v);
    std::swap(pVector, copy.pVector);
    std::swap(Size, copy.Size);
    std::swap(StartIndex, copy.StartIndex);
    return *this;
}

template <class T>
TVector<T> TVector<T>::operator+(const T& val) const {
    TVector result(Size, StartIndex);
    int count = Size - StartIndex;
    for (int i = 0; i < count; ++i) {
        result.pVector[i] = pVector[i] + val;
    }
    return result;
}

template <class T>
TVector<T> TVector<T>::operator-(const T& val) const {
    TVector result(Size, StartIndex);
    int count = Size - StartIndex;
    for (int i = 0; i < count; ++i) {
        result.pVector[i] = pVector[i] - val;
    }
    return result;
}

template <class T>
TVector<T> TVector<T>::operator*(const T& val) const {
    TVector result(Size, StartIndex);
    int count = Size - StartIndex;
    for (int i = 0; i < count; ++i) {
        result.pVector[i] = pVector[i] * val;
    }
    return result;
}

template <class T>
TVector<T> TVector<T>::operator+(const TVector& v) const {
    if (Size != v.Size || StartIndex != v.StartIndex) {
        throw std::invalid_argument("Vector ranges must match");
    }
    TVector result(Size, StartIndex);
    int count = Size - StartIndex;
    for (int i = 0; i < count; ++i) {
        result.pVector[i] = pVector[i] + v.pVector[i];
    }
    return result;
}

template <class T>
TVector<T> TVector<T>::operator-(const TVector& v) const {
    if (Size != v.Size || StartIndex != v.StartIndex) {
        throw std::invalid_argument("Vector ranges must match");
    }
    TVector result(Size, StartIndex);
    int count = Size - StartIndex;
    for (int i = 0; i < count; ++i) {
        result.pVector[i] = pVector[i] - v.pVector[i];
    }
    return result;
}

template <class T>
T TVector<T>::operator*(const TVector& v) const {
    if (Size != v.Size || StartIndex != v.StartIndex) {
        throw std::invalid_argument("Vector ranges must match");
    }
    T result{};
    int count = Size - StartIndex;
    for (int i = 0; i < count; ++i) {
        result += pVector[i] * v.pVector[i];
    }
    return result;
}

namespace lab2_detail {
    inline int checkedMatrixSize(int size) {
        if (size < 0 || size > MAX_MATRIX_SIZE) {
            throw std::invalid_argument("Invalid matrix size");
        }
        return size;
    }
}

template <class T>
TMatrix<T>::TMatrix(int s) : TVector<TVector<T>>(lab2_detail::checkedMatrixSize(s)) {
    for (int i = 0; i < s; ++i) {
        (*this)[i] = TVector<T>(s, i);
    }
}

template <class T>
TMatrix<T>::TMatrix(const TMatrix& mt) : TVector<TVector<T>>(mt) {}

template <class T>
TMatrix<T>::TMatrix(const TVector<TVector<T>>& mt) : TMatrix(mt.GetSize()) {
    if (mt.GetStartIndex() != 0) {
        throw std::invalid_argument("Missing matrix rows");
    }
    int n = mt.GetSize();
    for (int i = 0; i < n; ++i) {
        const TVector<T>& row = mt[i];
        if (row.GetSize() != n || row.GetStartIndex() > i) {
            throw std::invalid_argument("Invalid matrix row");
        }
        for (int j = row.GetStartIndex(); j < i; ++j) {
            if (row[j] != T{}) {
                throw std::invalid_argument("Nonzero entry below diagonal");
            }
        }
        for (int j = i; j < n; ++j) {
            (*this)[i][j] = row[j];
        }
    }
}

template <class T>
bool TMatrix<T>::operator==(const TMatrix& mt) const {
    return TVector<TVector<T>>::operator==(mt);
}

template <class T>
bool TMatrix<T>::operator!=(const TMatrix& mt) const {
    return !(*this == mt);
}

template <class T>
TMatrix<T>& TMatrix<T>::operator=(const TMatrix& mt) {
    TVector<TVector<T>>::operator=(mt);
    return *this;
}

template <class T>
TMatrix<T> TMatrix<T>::operator+(const TMatrix& mt) const {
    int n = this->GetSize();
    if (n != mt.GetSize()) {
        throw std::invalid_argument("Matrix sizes must match");
    }

    TMatrix result(n);
    for (int row = 0; row < n; ++row) {
        for (int col = row; col < n; ++col) {
            result[row][col] = (*this)[row][col] + mt[row][col];
        }
    }
    return result;
}

template <class T>
TMatrix<T> TMatrix<T>::operator-(const TMatrix& mt) const {
    int n = this->GetSize();
    if (n != mt.GetSize()) {
        throw std::invalid_argument("Matrix sizes must match");
    }

    TMatrix result(n);
    for (int row = 0; row < n; ++row) {
        for (int col = row; col < n; ++col) {
            result[row][col] = (*this)[row][col] - mt[row][col];
        }
    }
    return result;
}
