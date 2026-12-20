#pragma once
#include "utmatrix.h"
template <class ValType>
TMatrix<ValType>::TMatrix(int s) : TVector<TVector<ValType>>(s) {
    if (s < 0 || s > MAX_MATRIX_SIZE) {
        throw std::out_of_range("Invalid matrix size");
    }
    for (int i = 0; i < s; i++) {
        this->pVector[i] = TVector<ValType>(s, i);
    }
}
template <class ValType>
TMatrix<ValType>::TMatrix(const TMatrix& mt) : TVector<TVector<ValType>>(mt) {
}
template <class ValType>
TMatrix<ValType>::TMatrix(const TVector<TVector<ValType>>& mt) : TVector<TVector<ValType>>(mt) {
}
template <class ValType>
bool TMatrix<ValType>::operator==(const TMatrix& mt) const {
    return TVector<TVector<ValType>>::operator==(mt);
}
template <class ValType>
bool TMatrix<ValType>::operator!=(const TMatrix& mt) const {
    return !(*this == mt);
}
template <class ValType>
TMatrix<ValType>& TMatrix<ValType>::operator=(const TMatrix& mt) {
    if (this != &mt) {
        TVector<TVector<ValType>>::operator=(mt);
    }
    return *this;
}
template <class ValType>
TMatrix<ValType> TMatrix<ValType>::operator+(const TMatrix& mt) const {
    if (this->Size != mt.Size) {
        throw std::invalid_argument("Different matrix sizes");
    }
    return TVector<TVector<ValType>>::operator+(mt);
}
template <class ValType>
TMatrix<ValType> TMatrix<ValType>::operator-(const TMatrix& mt) const {
    if (this->Size != mt.Size) {
        throw std::invalid_argument("Different matrix sizes");
    }
    return TVector<TVector<ValType>>::operator-(mt);
}