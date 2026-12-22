// iblis: std:c++17
// Resizes the owner's array of 0x94-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_1402BFED0
{
    unsigned long long a00[18];     // 0x00
    unsigned int n90;               // 0x90
};
#pragma pack(pop)

struct Array_1402BFED0
{
    Element_1402BFED0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Grow_00000001402BF400;
void sub_00000001402BF400(Grow_00000001402BF400* pThis, unsigned long long nCount);   // 0x00000001402BF400

inline void Erase_1402BFED0(Array_1402BFED0* pArray, Element_1402BFED0* pFirst, Element_1402BFED0* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_1402BFED0));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_1402BFED0
{
    void* pUnknown00;                       // 0x00
    Array_1402BFED0* pArray;          // 0x08

    Element_1402BFED0* sub_00000001402BFED0(const unsigned long long& nSize);
};

// 0x00000001402BFED0
Element_1402BFED0* Owner_1402BFED0::sub_00000001402BFED0(const unsigned long long& nSize)
{
    Array_1402BFED0* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_1402BFED0(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_00000001402BF400(reinterpret_cast<Grow_00000001402BF400*>(pVec), nNew);
        for (Element_1402BFED0* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_1402BFED0();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
