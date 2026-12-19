// iblis: std:c++17
struct Element_140533650
{
    unsigned long long nKey;   // 0x00
    char aData[0x48 - 8];       // 0x08
};

struct Array_140533650
{
    Element_140533650* pData;        // 0x00
    unsigned long long nCount; // 0x08
    long long nCapacity;       // 0x10
};

inline Element_140533650* LowerBound_140533650(Element_140533650* pFirst, Element_140533650* pLast, const unsigned long long& nKey)
{
    while (pFirst != pLast)
    {
        Element_140533650* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->nKey < nKey)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    return pFirst;
}

// Finds the element with this key in the sorted array (lower_bound, then an equality check);
// returns the end of the array when there is none.
// 0x0000000140533650
Element_140533650* sub_0000000140533650(Array_140533650* pArray, const unsigned long long* pKey)
{
    Element_140533650* pEnd = pArray->pData + pArray->nCount;
    Element_140533650* pFirst = LowerBound_140533650(pArray->pData, pEnd, *pKey);
    Element_140533650* pResult = pEnd;
    if (pFirst == pEnd || !(*pKey < pFirst->nKey))
        pResult = pFirst;
    return pResult;
}
