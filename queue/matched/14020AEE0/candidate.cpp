// iblis: std:c++17
// Resizes the owner's array of 0x84-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_14020AEE0
{
    unsigned long long a00[16];     // 0x00
    unsigned int n80;               // 0x80
};
#pragma pack(pop)

struct Array_14020AEE0
{
    Element_14020AEE0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Grow_000000014020A460;
void sub_000000014020A460(Grow_000000014020A460* pThis, unsigned long long nCount);   // 0x000000014020A460

inline void Erase_14020AEE0(Array_14020AEE0* pArray, Element_14020AEE0* pFirst, Element_14020AEE0* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_14020AEE0));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_14020AEE0
{
    void* pUnknown00;                       // 0x00
    Array_14020AEE0* pArray;          // 0x08

    Element_14020AEE0* sub_000000014020AEE0(const unsigned long long& nSize);
};

// 0x000000014020AEE0
Element_14020AEE0* Owner_14020AEE0::sub_000000014020AEE0(const unsigned long long& nSize)
{
    Array_14020AEE0* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_14020AEE0(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_000000014020A460(reinterpret_cast<Grow_000000014020A460*>(pVec), nNew);
        for (Element_14020AEE0* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_14020AEE0();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
