#include <string.h>
#include <new>

// Only the field initialized to -1 has been identified in this record.
struct Element_1402C03B0
{
    char aPrefix[0x2FC];
    int nIndex;
    char aTail[0x4];
};

struct Grow_00000001402BEDA0
{
    Element_1402C03B0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bFixed : 1;
};
void sub_00000001402BEDA0(Grow_00000001402BEDA0* pThis, unsigned long long nCount);   // 0x00000001402BEDA0

inline void Erase_1402C03B0(Grow_00000001402BEDA0* pArray, Element_1402C03B0* pFirst, Element_1402C03B0* pLast)
{
    if (pFirst != pLast)
    {
        auto pEnd = pArray->pData + pArray->nSize;
        auto nCount = pEnd - pLast;
        memcpy(pFirst, pLast, nCount * sizeof(Element_1402C03B0));
        pArray->nSize = pFirst + nCount - pArray->pData;
    }
}

inline void Resize_1402C03B0(Grow_00000001402BEDA0* pArray, unsigned long long nSize)
{
    if (nSize < pArray->nSize)
        Erase_1402C03B0(pArray, pArray->pData + nSize, pArray->pData + pArray->nSize);
    else if (nSize > pArray->nSize)
    {
        sub_00000001402BEDA0(pArray, nSize);
        auto p = pArray->pData + pArray->nSize;
        auto pEnd = pArray->pData + nSize;
        while (p != pEnd)
        {
            new (p) Element_1402C03B0();
            p->nIndex = -1;
            ++p;
        }
        pArray->nSize = nSize;
    }
}

struct Context_1402C03B0
{
    void* pUnknown;
    Grow_00000001402BEDA0* pArray;
};

// Resize the array and return its storage.
// 0x00000001402C03B0
Element_1402C03B0* sub_00000001402C03B0(Context_1402C03B0* pContext, const unsigned long long* pCount)
{
    Resize_1402C03B0(pContext->pArray, *pCount);
    return pContext->pArray->pData;
}
