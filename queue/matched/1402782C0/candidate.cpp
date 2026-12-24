// iblis: std:c++17
// Resizes the owner's array of 0x4C-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_1402782C0
{
    unsigned long long a00[9];      // 0x00
    unsigned int n48;               // 0x48
};
#pragma pack(pop)

struct Array_1402782C0
{
    Element_1402782C0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Grow_00000001402777B0;
void sub_00000001402777B0(Grow_00000001402777B0* pThis, unsigned long long nCount);   // 0x00000001402777B0

inline void Erase_1402782C0(Array_1402782C0* pArray, Element_1402782C0* pFirst, Element_1402782C0* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_1402782C0));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_1402782C0
{
    void* pUnknown00;                       // 0x00
    Array_1402782C0* pArray;          // 0x08

    Element_1402782C0* sub_00000001402782C0(const unsigned long long& nSize);
};

// 0x00000001402782C0
Element_1402782C0* Owner_1402782C0::sub_00000001402782C0(const unsigned long long& nSize)
{
    Array_1402782C0* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_1402782C0(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_00000001402777B0(reinterpret_cast<Grow_00000001402777B0*>(pVec), nNew);
        for (Element_1402782C0* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_1402782C0();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
