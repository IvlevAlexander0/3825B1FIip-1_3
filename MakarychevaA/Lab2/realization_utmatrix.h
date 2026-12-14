#pragma once
#include "utmatrix.h"
#include <stdexcept>
#include <new>

inline int checkMatrixSize(int s)
{
    if (s < 0 || s > MAX_MATRIX_SIZE)
        throw std::invalid_argument("TMatrix: invalid size");
    return s;
}

template <class T>
T* allocateArray(int count)
{
    T* p = new(std::nothrow) T[count > 0 ? count : 1]();
    if (p == nullptr)
        throw std::bad_alloc();
    return p;
}

//TVector

template <class ValType>
TVector<ValType>::TVector(int s, int si)
{
    if (s < 0 || si < 0 || si > s)
        throw std::invalid_argument("TVector: invalid size or start index");
    if (s > MAX_VECTOR_SIZE)
        throw std::invalid_argument("TVector: size exceeds MAX_VECTOR_SIZE");

    Size = s;
    StartIndex = si;

    int count = Size - StartIndex;
    pVector = allocateArray<ValType>(count);
}

template <class ValType>
TVector<ValType>::TVector(const TVector& v)
{
    Size = v.Size;
    StartIndex = v.StartIndex;
    int count = Size - StartIndex;
    pVector = allocateArray<ValType>(count);
    for (int i = 0; i < count; ++i)
        pVector[i] = v.pVector[i];
}

template <class ValType>
TVector<ValType>::~TVector()
{
    delete[] pVector;
}

template <class ValType>
ValType& TVector<ValType>::operator[](int pos)
{
    if (pos < StartIndex || pos >= Size)
        throw std::out_of_range("TVector: index out of range");
    return pVector[pos - StartIndex];
}

template <class ValType>
const ValType& TVector<ValType>::operator[](int pos) const
{
    if (pos < StartIndex || pos >= Size)
        throw std::out_of_range("TVector: index out of range");
    return pVector[pos - StartIndex];
}

template <class ValType>
bool TVector<ValType>::operator==(const TVector& v) const
{
    if (Size != v.Size || StartIndex != v.StartIndex)
        return false;

    int count = Size - StartIndex;
    for (int i = 0; i < count; ++i)
        if (pVector[i] != v.pVector[i])
            return false;
    return true;
}

template <class ValType>
bool TVector<ValType>::operator!=(const TVector& v) const
{
    return !(*this == v);
}

template <class ValType>
TVector<ValType>& TVector<ValType>::operator=(const TVector& v)
{
    if (this == &v)
        return *this;

    int newCount = v.Size - v.StartIndex;
    int oldCount = Size - StartIndex;

    if (newCount != oldCount)
    {
        ValType* newBuf = allocateArray<ValType>(newCount);
        delete[] pVector;
        pVector = newBuf;
    }

    Size = v.Size;
    StartIndex = v.StartIndex;
    for (int i = 0; i < newCount; ++i)
        pVector[i] = v.pVector[i];
    return *this;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator+(const ValType& val) const
{
    TVector res(*this);
    int count = Size - StartIndex;
    for (int i = 0; i < count; ++i)
        res.pVector[i] += val;
    return res;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator-(const ValType& val) const
{
    TVector res(*this);
    int count = Size - StartIndex;
    for (int i = 0; i < count; ++i)
        res.pVector[i] -= val;
    return res;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator*(const ValType& val) const
{
    TVector res(*this);
    int count = Size - StartIndex;
    for (int i = 0; i < count; ++i)
        res.pVector[i] *= val;
    return res;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator+(const TVector& v) const
{
    if (Size != v.Size || StartIndex != v.StartIndex)
        throw std::invalid_argument("TVector: size/startIndex mismatch");

    TVector res(*this);
    int count = Size - StartIndex;
    for (int i = 0; i < count; ++i)
        res.pVector[i] += v.pVector[i];
    return res;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator-(const TVector& v) const
{
    if (Size != v.Size || StartIndex != v.StartIndex)
        throw std::invalid_argument("TVector: size/startIndex mismatch");

    TVector res(*this);
    int count = Size - StartIndex;
    for (int i = 0; i < count; ++i)
        res.pVector[i] -= v.pVector[i];
    return res;
}

template <class ValType>
ValType TVector<ValType>::operator*(const TVector& v) const
{
    if (Size != v.Size || StartIndex != v.StartIndex)
        throw std::invalid_argument("TVector: size/startIndex mismatch");

    ValType sum = ValType{};
    int count = Size - StartIndex;
    for (int i = 0; i < count; ++i)
        sum += pVector[i] * v.pVector[i];
    return sum;
}

//TMatrix

template <class ValType>
TMatrix<ValType>::TMatrix(int s)
    : TVector<TVector<ValType>>(checkMatrixSize(s), 0)
{
    for (int i = 0; i < s; ++i)
    {
        this->pVector[i] = TVector<ValType>(s, i);
    }
}

template <class ValType>
TMatrix<ValType>::TMatrix(const TMatrix& mt)
    : TVector<TVector<ValType>>(mt)
{
}

template <class ValType>
TMatrix<ValType>::TMatrix(const TVector<TVector<ValType>>& mt)
    : TVector<TVector<ValType>>(mt)
{
    int n = this->Size;

    if (n < 0 || n > MAX_MATRIX_SIZE)
        throw std::invalid_argument("TMatrix: invalid matrix size");

    if (this->StartIndex != 0)
        throw std::invalid_argument("TMatrix: matrix start index must be 0");

    for (int i = 0; i < n; ++i)
    {
        if (this->pVector[i].GetSize() != n)
            throw std::invalid_argument("TMatrix: row size must equal matrix size");
        if (this->pVector[i].GetStartIndex() != i)
            throw std::invalid_argument("TMatrix: row start index must equal row number");
    }
}

template <class ValType>
bool TMatrix<ValType>::operator==(const TMatrix& mt) const
{
    return TVector<TVector<ValType>>::operator==(mt);
}

template <class ValType>
bool TMatrix<ValType>::operator!=(const TMatrix& mt) const
{
    return !(*this == mt);
}

template <class ValType>
TMatrix<ValType>& TMatrix<ValType>::operator=(const TMatrix& mt)
{
    TVector<TVector<ValType>>::operator=(mt);
    return *this;
}

template <class ValType>
TMatrix<ValType> TMatrix<ValType>::operator+(const TMatrix& mt) const
{
    if (this->GetSize() != mt.GetSize())
        throw std::invalid_argument("TMatrix: size mismatch");

    TMatrix res(*this);
    for (int i = 0; i < this->GetSize(); ++i)
        res[i] = (*this)[i] + mt[i];
    return res;
}

template <class ValType>
TMatrix<ValType> TMatrix<ValType>::operator-(const TMatrix& mt) const
{
    if (this->GetSize() != mt.GetSize())
        throw std::invalid_argument("TMatrix: size mismatch");

    TMatrix res(*this);
    for (int i = 0; i < this->GetSize(); ++i)
        res[i] = (*this)[i] - mt[i];
    return res;
}
