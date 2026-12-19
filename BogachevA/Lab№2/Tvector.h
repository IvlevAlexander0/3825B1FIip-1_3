#pragma once
#include "utmatrix.h"
#include <iostream>
#include <stdexcept>
template <class ValType>
TVector<ValType>::TVector(int s, int si) {
    if (s < 0 || s > MAX_VECTOR_SIZE) {
        throw std::out_of_range("Invalid vector size");
    }
    if (si < 0 || si > s) {
        throw std::invalid_argument("Invalid start index");
    }
    Size = s;
    StartIndex = si;
    if (Size - StartIndex == 0) {
        pVector = nullptr;
    }
    else {
        pVector = new ValType[Size - StartIndex];

        for (int i = 0; i < Size - StartIndex; i++) {
            pVector[i] = ValType();
        }
    }
}
template <class ValType>
TVector<ValType>::TVector(const TVector& v) {
    Size = v.Size;
    StartIndex = v.StartIndex;
    if (Size - StartIndex == 0) {
        pVector = nullptr;
    }
    else {
        pVector = new ValType[Size - StartIndex];
        for (int i = 0; i < Size - StartIndex; i++) {
            pVector[i] = v.pVector[i];
        }
    }
}
template <class ValType>
TVector<ValType>::~TVector() {
    delete[] pVector;
    pVector = nullptr;
    Size = 0;
    StartIndex = 0;
}
template <class ValType>
ValType& TVector<ValType>::operator[](int pos) {
    if (pos < StartIndex || pos >= Size) {
        throw std::out_of_range("Vector index out of range");
    }
    return pVector[pos - StartIndex];
}
template <class ValType>
const ValType& TVector<ValType>::operator[](int pos) const {
    if (pos < StartIndex || pos >= Size) {
        throw std::out_of_range("Vector index out of range");
    }
    return pVector[pos - StartIndex];
}
template <class ValType>
bool TVector<ValType>::operator==(const TVector& v) const {
    if (Size != v.Size || StartIndex != v.StartIndex) {
        return false;
    }
    for (int i = 0; i < Size - StartIndex; i++) {
        if (pVector[i] != v.pVector[i]) {
            return false;
        }
    }
    return true;
}
template <class ValType>
bool TVector<ValType>::operator!=(const TVector& v) const {
    return !(*this == v);
}
template <class ValType>
TVector<ValType>& TVector<ValType>::operator=(const TVector& v) {
    if (this != &v) {
        if (Size - StartIndex != v.Size - v.StartIndex) {
            delete[] pVector;
            if (v.Size - v.StartIndex == 0) {
                pVector = nullptr;
            }
            else {
                pVector = new ValType[v.Size - v.StartIndex];
            }
        }
        Size = v.Size;
        StartIndex = v.StartIndex;
        for (int i = 0; i < Size - StartIndex; i++) {
            pVector[i] = v.pVector[i];
        }
    }
    return *this;
}
template <class ValType>
TVector<ValType> TVector<ValType>::operator+(const ValType& val) const {
    TVector<ValType> result(*this);
    for (int i = 0; i < Size - StartIndex; i++) {
        result.pVector[i] += val;
    }
    return result;
}
template <class ValType>
TVector<ValType> TVector<ValType>::operator-(const ValType& val) const {
    TVector<ValType> result(*this);
    for (int i = 0; i < Size - StartIndex; i++) {
        result.pVector[i] -= val;
    }
    return result;
}
template <class ValType>
TVector<ValType> TVector<ValType>::operator*(const ValType& val) const {
    TVector<ValType> result(*this);
    for (int i = 0; i < Size - StartIndex; i++) {
        result.pVector[i] *= val;
    }
    return result;
}
template <class ValType>
TVector<ValType> TVector<ValType>::operator+(const TVector& v) const {
    if (Size != v.Size || StartIndex != v.StartIndex) {
        throw std::invalid_argument("Vectors have different sizes");
    }
    TVector<ValType> result(*this);
    for (int i = 0; i < Size - StartIndex; i++) {
        result.pVector[i] = result.pVector[i] + v.pVector[i];
    }
    return result;
}
template <class ValType>
TVector<ValType> TVector<ValType>::operator-(const TVector& v) const {
    if (Size != v.Size || StartIndex != v.StartIndex) {
        throw std::invalid_argument("Vectors have different sizes");
    }
    TVector<ValType> result(*this);
    for (int i = 0; i < Size - StartIndex; i++) {
        result.pVector[i] = result.pVector[i] - v.pVector[i];
    }
    return result;
}
template <class ValType>
ValType TVector<ValType>::operator*(const TVector& v) const {
    if (Size != v.Size || StartIndex != v.StartIndex) {
        throw std::invalid_argument("Vectors have different sizes");
    }
    ValType result = ValType();
    for (int i = 0; i < Size - StartIndex; i++) {
        result += pVector[i] * v.pVector[i];
    }
    return result;
}