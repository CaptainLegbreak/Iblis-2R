extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned long long nSize);
#pragma function(memcpy)

struct Elem_140269BB0
{
    unsigned long long a;
    unsigned long long b;
    unsigned long long c;
    unsigned long long d;
};

struct Vec_140269BB0
{
    Elem_140269BB0* pData;              // 0x00
    unsigned long long nSize;           // 0x08

    void sub_0000000140268B30(unsigned long long nNewSize);   // 0x0000000140268B30

    void erase(Elem_140269BB0* pFirst, Elem_140269BB0* pLast)
    {
        if (pFirst != pLast)
        {
            Elem_140269BB0* pEnd = pData + nSize;
            unsigned long long nCount = (unsigned long long)(pEnd - pLast);
            memcpy(pFirst, pLast, nCount * sizeof(Elem_140269BB0));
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
            sub_0000000140268B30(nNewSize);
            Elem_140269BB0* pCur = pData + nSize;
            Elem_140269BB0* pEnd = pData + nNewSize;
            for (; pCur != pEnd; ++pCur)
            {
                *pCur = {};
            }
            nSize = nNewSize;
        }
    }
};

struct Owner_140269BB0
{
    void* p0;                           // 0x00
    Vec_140269BB0* pVec;                // 0x08
};

// 0x0000000140269BB0
Elem_140269BB0* sub_0000000140269BB0(Owner_140269BB0* pThis, const unsigned long long* pNewSize)
{
    pThis->pVec->resize(*pNewSize);
    return pThis->pVec->pData;
}
