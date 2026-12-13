inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Element_140F07730
{
    unsigned long long a;                   // 0x00
    unsigned long long b;                   // 0x08
    unsigned long long c;                   // 0x10
};

struct Array_140F07730
{
    Element_140F07730* pData;               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};

bool sub_00000001407EFEA0(Array_140F07730* pThis, unsigned int nCount);   // 0x00000001407EFEA0

// Copy constructor: reserves room for the source's elements, then copy-constructs each one in place.
// 0x0000000140F07730
Array_140F07730* sub_0000000140F07730(Array_140F07730* pThis, const Array_140F07730* pOther)
{
    pThis->pData = 0;
    pThis->nCount = 0;
    pThis->nCapacity = 0;
    Element_140F07730* pSource = pOther->pData;
    unsigned int nCount = pOther->nCount;
    if (pSource && nCount && sub_00000001407EFEA0(pThis, nCount))
    {
        pThis->nCount = nCount;
        Element_140F07730* pDest = pThis->pData;
        for (unsigned int i = 0; i < nCount; ++i)
            new (&pDest[i]) Element_140F07730(pSource[i]);
    }
    return pThis;
}
