// iblis: std:c++17
// Resizes the owner's array of 0x4C-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_1402C0060
{
    unsigned long long a00[9];      // 0x00
    unsigned int n48;               // 0x48
};
#pragma pack(pop)

struct Array_1402C0060
{
    Element_1402C0060* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Grow_00000001402BF540;
void sub_00000001402BF540(Grow_00000001402BF540* pThis, unsigned long long nCount);   // 0x00000001402BF540

inline void Erase_1402C0060(Array_1402C0060* pArray, Element_1402C0060* pFirst, Element_1402C0060* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_1402C0060));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_1402C0060
{
    void* pUnknown00;                       // 0x00
    Array_1402C0060* pArray;          // 0x08

    Element_1402C0060* sub_00000001402C0060(const unsigned long long& nSize);
};

// 0x00000001402C0060
Element_1402C0060* Owner_1402C0060::sub_00000001402C0060(const unsigned long long& nSize)
{
    Array_1402C0060* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_1402C0060(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_00000001402BF540(reinterpret_cast<Grow_00000001402BF540*>(pVec), nNew);
        for (Element_1402C0060* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_1402C0060();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
