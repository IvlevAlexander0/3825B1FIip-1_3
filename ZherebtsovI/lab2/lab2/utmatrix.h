#pragma once

#include "../../../includes/Lab2/utmatrix.h"

template <class ValType>
TVector<ValType>::TVector(int s, int si) : Size(s), StartIndex(si) {
    if (Size <= 0 || Size > MAX_VECTOR_SIZE) {
        throw std::length_error("Size out of range");
    }

    if (StartIndex < 0 || StartIndex > MAX_VECTOR_SIZE - Size) {
        throw std::out_of_range("Start index out of range");
    }

    pVector = new ValType[Size]{};
}

template <typename ValType>
TVector<ValType>::TVector(const TVector& v) : Size(v.Size), StartIndex(v.StartIndex) { // конструктор копирования
    pVector = new ValType[Size];

    for (size_t i = 0; i < Size; ++i) {
        pVector[i] = v.pVector[i];
    }
}

template <class ValType>
TVector<ValType>::~TVector() {
    delete[] pVector;
}

template <class ValType>
ValType& TVector<ValType>::operator[](int pos) {  // доступ
    return pVector[pos];
}

template <class ValType>
const ValType& TVector<ValType>::operator[](int pos) const {  // доступ        
    return pVector[pos];
}

template <class ValType>
bool TVector<ValType>::operator==(const TVector& v) const {   // сравнение
    if (Size != v.Size || StartIndex != v.StartIndex) {
        return false;
    }

    for (size_t i = 0; i < Size; ++i) {
        if (pVector[i] != v.pVector[i]) {
            return false;
        }
    }

    return true;
}

template <class ValType>
bool TVector<ValType>::operator!=(const TVector& v) const {   // сравнение
    return !(*this == v);
}

template <class ValType>
TVector<ValType>& TVector<ValType>::operator=(const TVector& v) {  // присваивание
    if (this == &v) {
        return *this;
    }
        
    if (Size != v.Size) {
        ValType *temp = new ValType[v.Size];
        delete[] pVector;
        pVector = temp;
        Size = v.Size; 
    }

    StartIndex = v.StartIndex;

    for (size_t i = 0; i < Size; ++i) {
        pVector[i] = v.pVector[i];
    }

    return *this;
}

// скалярные операции
template <class ValType>
TVector<ValType> TVector<ValType>::operator+(const ValType& val) const {  // прибавить скаляр
    TVector result(*this);

    for (size_t i = 0; i < Size; ++i) {
        result.pVector[i] += val;
    }

    return result;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator-(const ValType& val) const {  // вычесть скаляр
    TVector result(*this);

    for (size_t i = 0; i < Size; ++i) {
        result.pVector[i] -= val;
    }

    return result;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator*(const ValType& val) const {  // умножить на скаляр
    TVector result(*this);

    for (size_t i = 0; i < Size; ++i) {
        result.pVector[i] *= val;
    }

    return result;
}

// векторные операции
template <class ValType>
TVector<ValType> TVector<ValType>::operator+(const TVector& v) const { // сложение
    if (Size != v.Size || StartIndex != v.StartIndex) {
        throw std::invalid_argument("Can't perform addition on vectors of different sizes or start indexes");
    }

    TVector result(*this);

    for (size_t i = 0; i < Size; ++i) {
        result.pVector[i] += v.pVector[i];
    }

    return result;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator-(const TVector& v) const {    // вычитание
    if (Size != v.Size || StartIndex != v.StartIndex) {
        throw std::invalid_argument("Can't perform subtraction on vectors of different sizes or or start indexes");
    }

    TVector result(*this);

    for (size_t i = 0; i < Size; ++i) {
        result.pVector[i] -= v.pVector[i];
    }

    return result;
} 

template <class ValType>
ValType TVector<ValType>::operator*(const TVector& v) const {    // скалярное произведение
    if (Size != v.Size || StartIndex != v.StartIndex) {
        throw std::invalid_argument("Can't perform dot product on vectors of different sizes");
    }

    ValType result{};

    for (size_t i = 0; i < Size; ++i) {
        result += pVector[i] * v.pVector[i];
    }

    return result;
}

//Матрица

template <class ValType>
TMatrix<ValType>::TMatrix(int s) : TVector<TVector<ValType>>(s) {
    if (s <= 0 || s > MAX_MATRIX_SIZE) {
        throw std::length_error("Size out of range");
    }

    for (size_t i = 0; i < s; ++i) {
        TVector<ValType> vec(s - i, i);
        TMatrix::pVector[i] = vec;
    }
}

template <class ValType>
TMatrix<ValType>::TMatrix(const TMatrix& mt) : TVector<TVector<ValType>>(mt.Size) { // копирование
    for (size_t i = 0; i < mt.Size; ++i) {
        TMatrix::pVector[i] = mt.pVector[i];
    }
}

template <class ValType>
TMatrix<ValType>::TMatrix(const TVector<TVector<ValType>>& mt) : TVector<TVector<ValType>>(mt) {} // преобразование типа

template <class ValType>
bool TMatrix<ValType>::operator==(const TMatrix& mt) const { // сравнение
    if (TMatrix::Size != mt.Size) {
        return false;
    }

    for (size_t i = 0; i < TMatrix::Size; ++i) {
        if (TMatrix::pVector[i] != mt[i]) {
            return false;
        }
    }
    return true;
}

template <class ValType>
bool TMatrix<ValType>::operator!=(const TMatrix& mt) const { // сравнение
    return !(*this == mt);
}

template <class ValType>
TMatrix<ValType>& TMatrix<ValType>::operator= (const TMatrix& mt) { // присваивание
    if (this == &mt) {
        return *this;
    }

    if (TMatrix::Size != mt.Size) {
        delete[] TMatrix::pVector;
        TVector<ValType>* temp = new TVector<ValType>[mt.Size];
        TMatrix::pVector = temp;
        TMatrix::Size = mt.Size;
    }

    for (size_t i = 0; i < TMatrix::Size; ++i) {
        TMatrix::pVector[i] = mt[i];
    }

    return *this;
}

template <class ValType>
TMatrix<ValType> TMatrix<ValType>::operator+ (const TMatrix& mt) const { // сложение
    if (TMatrix::Size != mt.Size) {
        throw std::invalid_argument("Can't perform addition on matrix of different sizes");
    }

    TMatrix result(*this);

    for (size_t i = 0; i < TMatrix::Size; ++i) {
        result[i] = result[i] + mt[i];
    }

    return result;
}

template <class ValType>
TMatrix<ValType> TMatrix<ValType>::operator- (const TMatrix& mt) const { // вычитание
    if (TMatrix::Size != mt.Size) {
        throw std::invalid_argument("Can't perform subtraction on matrix of different sizes");
    }

    TMatrix result(*this);

    for (size_t i = 0; i < TMatrix::Size; ++i) {
        result[i] = result[i] - mt[i];
    }

    return result;
}