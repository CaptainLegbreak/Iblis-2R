struct Element_140929540
{
    void* pData;                            // 0x000
    unsigned long long nSize;               // 0x008
    unsigned long long nCapacity;           // 0x010
    unsigned char inlineBuffer[0x400];      // 0x018
};

void sub_00000001405A3500(Element_140929540* pDest, Element_140929540* pSrc); // 0x00000001405A3500

// Constructs each destination element from the matching source element and returns the end.
// 0x0000000140929540
Element_140929540* sub_0000000140929540(void* pAllocator, Element_140929540* pFirst, Element_140929540* pLast, Element_140929540* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        pDest->pData = pDest->inlineBuffer;
        pDest->nSize = 0;
        pDest->nCapacity = 0x8000000000000010ull;
        sub_00000001405A3500(pDest, pFirst);
    }
    return pDest;
}
