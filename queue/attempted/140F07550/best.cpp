// Copy constructor of an array of 16-byte elements: starts empty, reserves the source's count and copies each element.
struct Element_140F07550
{
    unsigned long long aData[2];
};
struct Array_140F07550
{
    Element_140F07550* pData;
    unsigned int nCount;                        // 0x08
    unsigned int nCapacity;                     // 0x0C
};

inline void* operator new(unsigned long long, void* pWhere)
{
    return pWhere;
}

bool sub_0000000140816520(Array_140F07550* pArray, unsigned int nCount);   // 0x0000000140816520

// 0x0000000140F07550
Array_140F07550* sub_0000000140F07550(Array_140F07550* pArray, const Array_140F07550* pSource)
{
    pArray->pData = nullptr;
    *reinterpret_cast<unsigned long long*>(&pArray->nCount) = 0;
    const Element_140F07550* pFrom = pSource->pData;
    unsigned int nCount = pSource->nCount;
    if (pFrom && nCount && sub_0000000140816520(pArray, nCount))
    {
        pArray->nCount = nCount;
        Element_140F07550* pTo = pArray->pData;
        for (unsigned int i = 0; i < nCount; ++i)
            new (&pTo[i]) Element_140F07550(pFrom[i]);
    }
    return pArray;
}
