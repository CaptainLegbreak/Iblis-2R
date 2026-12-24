#include <cstring>

#pragma function(memcpy)

struct Elem_140222D10
{
    unsigned long long a;
    unsigned long long b;
    unsigned long long c;
    unsigned long long d;
};

struct Vec_140222D10
{
    Elem_140222D10* pData;              // 0x00
    unsigned long long nSize;           // 0x08

    void sub_0000000140221C50(unsigned long long nNewSize);   // 0x0000000140221C50

    void erase(Elem_140222D10* pFirst, Elem_140222D10* pLast)
    {
        if (pFirst != pLast)
        {
            Elem_140222D10* pEnd = pData + nSize;
            unsigned long long nCount = (unsigned long long)(pEnd - pLast);
            memcpy(pFirst, pLast, nCount * sizeof(Elem_140222D10));
            nSize = (unsigned long long)((pFirst + nCount) - pData);
        }
    }

    void resize(unsigned long long nNewSize)
    {
        if (nNewSize < nSize)
        {
            erase(pData + nNewSize, pData + nSize);
        }
        else if (nNewSize > nSize)
        {
            sub_0000000140221C50(nNewSize);
            Elem_140222D10* pCur = pData + nSize;
            Elem_140222D10* pEnd = pData + nNewSize;
            for (; pCur != pEnd; ++pCur)
            {
                *pCur = {};
            }
            nSize = nNewSize;
        }
    }
};

struct Owner_140222D10
{
    void* p0;                           // 0x00
    Vec_140222D10* pVec;                // 0x08
};

// 0x0000000140222D10
Elem_140222D10* sub_0000000140222D10(Owner_140222D10* pThis, const unsigned long long* pNewSize)
{
    pThis->pVec->resize(*pNewSize);
    return pThis->pVec->pData;
}
