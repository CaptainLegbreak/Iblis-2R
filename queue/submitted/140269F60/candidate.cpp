#include <string.h>
#include <new>

// Only the field initialized to -1 has been identified in this record.
struct Element_140269F60
{
    char aPrefix[0x90];
    int nIndex;
    char aTail[0x138];
};

struct Grow_0000000140268730
{
    Element_140269F60* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bFixed : 1;
};
void sub_0000000140268730(Grow_0000000140268730* pThis, unsigned long long nCount);   // 0x0000000140268730

inline void Erase_140269F60(Grow_0000000140268730* pArray, Element_140269F60* pFirst, Element_140269F60* pLast)
{
    if (pFirst != pLast)
    {
        auto pEnd = pArray->pData + pArray->nSize;
        auto nCount = pEnd - pLast;
        memcpy(pFirst, pLast, nCount * sizeof(Element_140269F60));
        pArray->nSize = pFirst + nCount - pArray->pData;
    }
}

inline void Resize_140269F60(Grow_0000000140268730* pArray, unsigned long long nSize)
{
    if (nSize < pArray->nSize)
        Erase_140269F60(pArray, pArray->pData + nSize, pArray->pData + pArray->nSize);
    else if (nSize > pArray->nSize)
    {
        sub_0000000140268730(pArray, nSize);
        auto p = pArray->pData + pArray->nSize;
        auto pEnd = pArray->pData + nSize;
        while (p != pEnd)
        {
            new (p) Element_140269F60();
            p->nIndex = -1;
            ++p;
        }
        pArray->nSize = nSize;
    }
}

struct Context_140269F60
{
    void* pUnknown;
    Grow_0000000140268730* pArray;
};

// Resize the array and return its storage.
// 0x0000000140269F60
Element_140269F60* sub_0000000140269F60(Context_140269F60* pContext, const unsigned long long* pCount)
{
    Resize_140269F60(pContext->pArray, *pCount);
    return pContext->pArray->pData;
}
