// ННГУ, ВМК, Курс "Методы программирования-2", С++, ООП
//
// tset.h - Copyright (c) Гергель В.П. 07.05.2001
//   Переработано для Microsoft Visual Studio 2008 Сысоевым А.В. (19.04.2015)
//
// Множество

#pragma once

#include "tbitfield.h"

class TSet
{
private:
  int MaxPower;       // максимальная мощность множества
  TBitField BitField; // битовое поле для хранения характеристического вектора
public:
    TSet(int mp) : MaxPower(mp), BitField(mp) {};

    TSet(const TSet& s) : MaxPower(s.MaxPower), BitField(s.BitField) {};
    
    TSet(const TBitField& bf) : MaxPower(bf.GetLength()), BitField(bf) {};

    operator TBitField() { // преобразование типа к битовому полю
        return BitField;
    }

   // доступ к битам
   int GetMaxPower(void) const { // максимальная мощность множества
       return MaxPower;
   }

   void InsElem(const int Elem) { // включить элемент в множество
       BitField.SetBit(Elem);
   }

   void DelElem(const int Elem) { // удалить элемент из множества
       BitField.ClrBit(Elem);
   }

   int IsMember(const int Elem) const { // проверить наличие элемента в множестве
       return BitField.GetBit(Elem);
   }

  // теоретико-множественные операции
   int operator== (const TSet& s) const { // сравнение
       return BitField == s.BitField;
   }
   int operator!= (const TSet& s) const { // сравнение
       return BitField != s.BitField;
   }

   TSet& operator=(const TSet& s) { // присваивание
       if (this == &s) {
           return *this;
       }

       MaxPower = s.MaxPower;
       BitField = s.BitField;
       
       return *this;
   }
  
   TSet operator+ (const int Elem) { // объединение с элементом. Элемент должен быть из того же универса
       TSet result(*this);

       result.InsElem(Elem);

       return result;
   }

   TSet operator- (const int Elem) { // разность с элементом. Элемент должен быть из того же универса
       TSet result(*this);

       result.DelElem(Elem);

       return result;
   }

  TSet operator+ (const TSet& s) { // объединение
      TSet result(BitField | s.BitField);

      return result;
  }
  
  TSet operator* (const TSet& s) { // пересечение
      TSet result(BitField & s.BitField);

      return result;
  }

  TSet operator~ (void) { // дополнение
      TSet result(~BitField);

      return result;
  }


  friend std::istream& operator>>(std::istream& istr, TSet& bf) {
      istr >> bf.BitField;

      return istr;
  }

  friend std::ostream& operator<<(std::ostream& ostr, const TSet& bf) {
      ostr << bf.BitField;

      return ostr;
  }
};
