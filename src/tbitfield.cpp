// ННГУ, ВМК, Курс "Методы программирования-2", С++, ООП
//
// tbitfield.cpp - Copyright (c) Гергель В.П. 07.05.2001
//   Переработано для Microsoft Visual Studio 2008 Сысоевым А.В. (19.04.2015)
//
// Битовое поле

#include "tbitfield.h"
#include <stdexcept>

// Fake variables used as placeholders in tests

TBitField::TBitField(int len)
{
    if (len < 0)
        throw std::invalid_argument("Negative length");
    BitLen = len;
    int bitsInElement = sizeof(TELEM) * 8;
    MemLen = (BitLen + bitsInElement - 1) / bitsInElement;
    pMem = new TELEM[MemLen];
    for (int i = 0; i < MemLen; i++) {
        pMem[i] = 0;
    }
}

TBitField::TBitField(const TBitField &bf) // конструктор копирования
{
    BitLen = bf.BitLen;
    MemLen = bf.MemLen;
    pMem = new TELEM[MemLen];
    for (int i = 0; i < MemLen; i++) {
        pMem[i] = bf.pMem[i];
    }
}

TBitField::~TBitField()
{
    delete[] pMem;
}

int TBitField::GetMemIndex(const int n) const // индекс Мем для бита n
{
    if (n < 0 || n >= BitLen)
        throw std::out_of_range("Invalid index");
    return n / (sizeof(TELEM) * 8);
}

TELEM TBitField::GetMemMask(const int n) const // битовая маска для бита n
{
    if (n < 0 || n >= BitLen)
        throw std::out_of_range("Invalid index");
    return TELEM(1) << (n % (sizeof(TELEM) * 8));
}

// доступ к битам битового поля

int TBitField::GetLength(void) const // получить длину (к-во битов)
{
    return BitLen;
}

void TBitField::SetBit(const int n) // установить бит
{
    if (n < 0 || n >= BitLen)
        throw std::out_of_range("Invalid index");
    pMem[GetMemIndex(n)] |= GetMemMask(n);
}

void TBitField::ClrBit(const int n) // очистить бит
{
    if (n < 0 || n >= BitLen)
        throw std::out_of_range("Invalid index");
    pMem[GetMemIndex(n)] &= ~GetMemMask(n);
}

int TBitField::GetBit(const int n) const // получить значение бита
{
    if (n < 0 || n >= BitLen)
        throw std::out_of_range("Invalid index");
    return (pMem[GetMemIndex(n)] & GetMemMask(n)) != 0;
}

// битовые операции

TBitField& TBitField::operator=(const TBitField &bf) // присваивание
{
    if (this == &bf)
        return *this;
    TELEM* newMem = new TELEM[bf.MemLen];
    for (int i = 0; i < bf.MemLen; i++)
        newMem[i] = bf.pMem[i];
    delete[] pMem;
    pMem = newMem;
    BitLen = bf.BitLen;
    MemLen = bf.MemLen;

return *this;
}

int TBitField::operator==(const TBitField &bf) const // сравнение
{
    if (BitLen != bf.BitLen)
        return 0;
    for (int i = 0; i < MemLen; i++) {
        if (pMem[i] != bf.pMem[i])
            return 0;
    }
    return 1;
}

int TBitField::operator!=(const TBitField &bf) const // сравнение
{
    return !(*this == bf);
}

TBitField TBitField::operator|(const TBitField &bf) // операция "или"
{
    int resultLen = (BitLen > bf.BitLen) ? BitLen : bf.BitLen;
    TBitField result(resultLen);
    for (int i = 0; i < resultLen; i++) {
        int bit1 = (i < BitLen) ? GetBit(i) : 0;
        int bit2 = (i < bf.BitLen) ? bf.GetBit(i) : 0;
        if (bit1 || bit2)
            result.SetBit(i);
    }
    return result;
}

TBitField TBitField::operator&(const TBitField &bf) // операция "и"
{
    int resultLen = (BitLen > bf.BitLen) ? BitLen : bf.BitLen;
    TBitField result(resultLen);
    for (int i = 0; i < resultLen; i++) {
        int bit1 = (i < BitLen) ? GetBit(i) : 0;
        int bit2 = (i < bf.BitLen) ? bf.GetBit(i) : 0;
        if (bit1 && bit2)
            result.SetBit(i);
    }
    return result;
}

TBitField TBitField::operator~(void) // отрицание
{
    TBitField result(BitLen);
    for (int i = 0; i < BitLen; i++) {
        if (!GetBit(i))
            result.SetBit(i);
    }
    return result;
}

// ввод/вывод

istream &operator>>(istream &istr, TBitField &bf) // ввод
{
    return istr;
}

ostream &operator<<(ostream &ostr, const TBitField &bf) // вывод
{
    return ostr;
}