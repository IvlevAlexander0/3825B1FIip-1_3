#include "../../../includes/Lab1/tset.h"

TSet::TSet(int mp) : MaxPower(mp), BitField(mp) {};

TSet::TSet(const TSet& s) : MaxPower(s.MaxPower), BitField(s.BitField) {};

TSet::TSet(const TBitField& bf) : MaxPower(bf.GetLength()), BitField(bf) {};

TSet::operator TBitField() { // преобразование типа к битовому полю
    return BitField;
}

// доступ к битам
int TSet::GetMaxPower(void) const { // максимальна€ мощность множества
    return MaxPower;
}

void TSet::InsElem(const int Elem) { // включить элемент в множество
    BitField.SetBit(Elem);
}

void TSet::DelElem(const int Elem) { // удалить элемент из множества
    BitField.ClrBit(Elem);
}

int TSet::IsMember(const int Elem) const { // проверить наличие элемента в множестве
    return BitField.GetBit(Elem);
}

// теоретико-множественные операции
int TSet::operator== (const TSet& s) const { // сравнение
    return BitField == s.BitField;
}
int TSet::operator!= (const TSet& s) const { // сравнение
    return BitField != s.BitField;
}

TSet& TSet::operator=(const TSet& s) { // присваивание
    if (this == &s) {
        return *this;
    }

    MaxPower = s.MaxPower;
    BitField = s.BitField;

    return *this;
}

TSet TSet::operator+ (const int Elem) { // объединение с элементом. Ёлемент должен быть из того же универса
    TSet result(*this);

    result.InsElem(Elem);

    return result;
}

TSet TSet::operator- (const int Elem) { // разность с элементом. Ёлемент должен быть из того же универса
    TSet result(*this);

    result.DelElem(Elem);

    return result;
}

TSet TSet::operator+ (const TSet& s) { // объединение
    TSet result(BitField | s.BitField);

    return result;
}

TSet TSet::operator* (const TSet& s) { // пересечение
    TSet result(BitField & s.BitField);

    return result;
}

TSet TSet::operator~ (void) { // дополнение
    TSet result(~BitField);

    return result;
}


std::istream& operator>>(std::istream& istr, TSet& bf) {
    istr >> bf.BitField;

    return istr;
}

std::ostream& operator<<(std::ostream& ostr, const TSet& bf) {
    ostr << bf.BitField;

    return ostr;
}
