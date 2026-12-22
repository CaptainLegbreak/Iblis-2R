// iblis: std:c++17
// Resizes the owner's array of 0x2C-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_140267BC0
{
    unsigned long long a0[4];      // 0x00
    unsigned long long n20;        // 0x20
    unsigned int n28;              // 0x28
};
#pragma pack(pop)

struct Grow_0000000140268CD0
{
    Element_140267BC0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

void sub_0000000140268CD0(Grow_0000000140268CD0* pThis, unsigned long long nCount);   // 0x0000000140268CD0

inline void Erase_140269E00(Grow_0000000140268CD0* pArray, Element_140267BC0* pFirst, Element_140267BC0* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_140267BC0));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_140269E00
{
    void* pUnknown00;                       // 0x00
    Grow_0000000140268CD0* pArray;          // 0x08

    Element_140267BC0* sub_0000000140269E00(const unsigned long long& nSize);
};

// 0x0000000140269E00
Element_140267BC0* Owner_140269E00::sub_0000000140269E00(const unsigned long long& nSize)
{
    Grow_0000000140268CD0* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_140269E00(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_0000000140268CD0(pVec, nNew);
        for (Element_140267BC0* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_140267BC0();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
