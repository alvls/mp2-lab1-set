// ННГУ, ВМК, Курс "Методы программирования-2", С++, ООП
//
// tbitfield.cpp - Copyright (c) Гергель В.П. 07.05.2001
//   Переработано для Microsoft Visual Studio 2008 Сысоевым А.В. (19.04.2015)
//
// Битовое поле

#include "tbitfield.h"

int TBitField::GetMemIndex(const int n) const {
  return n / (8 * sizeof(TELEM));
}

TELEM TBitField::GetMemMask(const int n) const {
  return 1u << (n % (8 * sizeof(TELEM)));
}

TBitField::TBitField(int len) {
  BitLen = len;
  MemLen = (len + 8 * sizeof(TELEM) - 1) / (8 * sizeof(TELEM));
  pMem = new TELEM[MemLen];
  for (int i = 0; i < MemLen; i++)
    pMem[i] = 0;
}

TBitField::TBitField(const TBitField &bf) {
  BitLen = bf.BitLen;
  MemLen = bf.MemLen;
  pMem = new TELEM[MemLen];
  for (int i = 0; i < MemLen; i++)
    pMem[i] = bf.pMem[i];
}

TBitField::~TBitField() {
  delete[] pMem;
}

int TBitField::GetLength(void) const {
  return BitLen;
}

void TBitField::SetBit(const int n) {
  if (n >= 0 && n < BitLen)
    pMem[GetMemIndex(n)] |= GetMemMask(n);
}

void TBitField::ClrBit(const int n) {
  if (n >= 0 && n < BitLen)
    pMem[GetMemIndex(n)] &= ~GetMemMask(n);
}

int TBitField::GetBit(const int n) const {
  if (n >= 0 && n < BitLen)
    return (pMem[GetMemIndex(n)] & GetMemMask(n)) ? 1 : 0;
  return 0;
}

TBitField& TBitField::operator=(const TBitField &bf) {
  if (this == &bf) return *this;
  delete[] pMem;
  BitLen = bf.BitLen;
  MemLen = bf.MemLen;
  pMem = new TELEM[MemLen];
  for (int i = 0; i < MemLen; i++)
    pMem[i] = bf.pMem[i];
  return *this;
}

int TBitField::operator==(const TBitField &bf) const {
  if (BitLen != bf.BitLen) return 0;
  for (int i = 0; i < MemLen; i++)
    if (pMem[i] != bf.pMem[i]) return 0;
  return 1;
}

int TBitField::operator!=(const TBitField &bf) const {
  return !(*this == bf);
}

TBitField TBitField::operator|(const TBitField &bf) {
  int len = (BitLen > bf.BitLen) ? BitLen : bf.BitLen;
  TBitField res(len);
  for (int i = 0; i < res.MemLen; i++) {
    TELEM a = (i < MemLen) ? pMem[i] : 0;
    TELEM b = (i < bf.MemLen) ? bf.pMem[i] : 0;
    res.pMem[i] = a | b;
  }
  return res;
}

TBitField TBitField::operator&(const TBitField &bf) {
  int len = (BitLen < bf.BitLen) ? BitLen : bf.BitLen;
  TBitField res(len);
  for (int i = 0; i < res.MemLen; i++) {
    TELEM a = (i < MemLen) ? pMem[i] : 0;
    TELEM b = (i < bf.MemLen) ? bf.pMem[i] : 0;
    res.pMem[i] = a & b;
  }
  return res;
}

TBitField TBitField::operator~(void) {
  TBitField res(*this);
  for (int i = 0; i < res.MemLen; i++)
    res.pMem[i] = ~res.pMem[i];
  int tail = res.BitLen % (8 * sizeof(TELEM));
  if (tail != 0)
    res.pMem[res.MemLen - 1] &= (1u << tail) - 1;
  return res;
}

istream &operator>>(istream &istr, TBitField &bf) {
  for (int i = 0; i < bf.BitLen; i++) {
    int b;
    istr >> b;
    if (b) bf.SetBit(i); else bf.ClrBit(i);
  }
  return istr;
}

ostream &operator<<(ostream &ostr, const TBitField &bf) {
  for (int i = 0; i < bf.BitLen; i++)
    ostr << bf.GetBit(i);
  return ostr;
}