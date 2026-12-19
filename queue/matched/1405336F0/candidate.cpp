// iblis: std:c++17
struct Element_1405336F0
{
    unsigned long long nKey;   // 0x00
    char aData[0x18 - 8];       // 0x08
};

struct Array_1405336F0
{
    Element_1405336F0* pData;        // 0x00
    unsigned long long nCount; // 0x08
    long long nCapacity;       // 0x10
};

inline Element_1405336F0* LowerBound_1405336F0(Element_1405336F0* pFirst, Element_1405336F0* pLast, const unsigned long long& nKey)
{
    while (pFirst != pLast)
    {
        Element_1405336F0* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->nKey < nKey)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    return pFirst;
}

// Finds the element with this key in the sorted array (lower_bound, then an equality check);
// returns the end of the array when there is none.
// 0x00000001405336F0
Element_1405336F0* sub_00000001405336F0(Array_1405336F0* pArray, const unsigned long long* pKey)
{
    Element_1405336F0* pEnd = pArray->pData + pArray->nCount;
    Element_1405336F0* pFirst = LowerBound_1405336F0(pArray->pData, pEnd, *pKey);
    Element_1405336F0* pResult = pEnd;
    if (pFirst == pEnd || !(*pKey < pFirst->nKey))
        pResult = pFirst;
    return pResult;
}
