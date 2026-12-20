#include "../../../includes/Lab1/tbitfield.h"

int TBitField::GetMemIndex(const int n) const {  // индекс в pћем дл€ бита n
	if (0 > n || n >= BitLen) {
		throw std::out_of_range("Index out of range");
	}

	return n >> 5;
}

TELEM TBitField::GetMemMask(const int n) const {  // битова€ маска дл€ бита n
	return 1 << (n & (32 - 1));
}

TBitField::TBitField(int len) : BitLen(len), MemLen(1 + ((len - 1) >> 5)) {
	if (len <= 0) {
		throw std::invalid_argument("Size can't be negative or zero");
	}

	pMem = new TELEM[MemLen]{};
}

TBitField::TBitField(const TBitField& bf) : BitLen(bf.BitLen), MemLen(bf.MemLen) {  // конструктор копировани€
	pMem = new TELEM[MemLen];

	for (size_t i = 0; i < MemLen; ++i) {
		pMem[i] = bf.pMem[i];
	}
}

TBitField::~TBitField() {
	delete[] pMem;
}

// доступ к битам
int TBitField::GetLength(void) const {  // получить длину (к-во битов)
	return BitLen;
}

void TBitField::SetBit(const int n) {  // установить бит
	pMem[GetMemIndex(n)] |= GetMemMask(n);
}

void TBitField::ClrBit(const int n) {
	pMem[GetMemIndex(n)] &= ~GetMemMask(n);
}

int TBitField::GetBit(const int n) const {  // получить значение бита
	return (pMem[GetMemIndex(n)] & GetMemMask(n)) != 0;
}

// битовые операции
int TBitField::operator==(const TBitField& bf) const {
	if (BitLen != bf.BitLen) {
		return 0;
	}

	for (size_t i = 0; i < MemLen; ++i) {
		if (pMem[i] != bf.pMem[i]) {
			return 0;
		}
	}

	return 1;
}

int TBitField::operator!=(const TBitField& bf) const {
	return !(*this == bf);
}

TBitField& TBitField::operator=(const TBitField& bf) {
	if (this == &bf) {
		return *this;
	}

	if (MemLen != bf.MemLen) {
		delete[] pMem;  // Ќаверное в общем случае лучше вызвать деструктор? 
		//this->~TBitField();

		MemLen = bf.MemLen;
		TELEM* temp = new TELEM[MemLen];
		pMem = temp;
	}

	BitLen = bf.BitLen;

	for (size_t i = 0; i < MemLen; ++i) {
		pMem[i] = bf.pMem[i];
	}

	return *this;
}

TBitField TBitField::operator|(const TBitField& bf) {
	if (BitLen != bf.BitLen) {
		throw std::invalid_argument("Bitwise operations can't performed on bit fields of different sizes");
	}

	TBitField result(BitLen);

	for (size_t i = 0; i < MemLen; ++i) {
		result.pMem[i] = pMem[i] | bf.pMem[i];
	}

	return result;
}

TBitField TBitField::operator&(const TBitField& bf) {
	if (BitLen != bf.BitLen) {
		throw std::invalid_argument("Bitwise operations can't performed on bit fields of different sizes");
	}

	TBitField result(BitLen);

	for (size_t i = 0; i < MemLen; ++i) {
		result.pMem[i] = pMem[i] & bf.pMem[i];
	}

	return result;
}

TBitField TBitField::operator~(void) {
	TBitField result(*this);

	for (size_t i = 0; i < MemLen; ++i) {
		result.pMem[i] = ~result.pMem[i];
	}

	return result;
}

std::istream& operator>>(std::istream& istr, TBitField& bf) {
	int ch = 0;

	while ((ch = istr.get()) == '\n');

	bool canRead = true;

	for (size_t i = 0; i < bf.BitLen; ++i) {
		if (canRead) {
			if (ch == '1') {
				bf.SetBit(i);
			}
			else {
				bf.ClrBit(i);
			}

			ch = istr.get();
			canRead = (ch == '0' || ch == '1');
		}
		else {
			bf.ClrBit(i);
		}
	}

	return istr;
}

std::ostream& operator<<(std::ostream& ostr, const TBitField& bf) {
	for (size_t i = 0; i < bf.BitLen; ++i) {
		ostr << bf.GetBit(i);
	}

	return ostr;
}