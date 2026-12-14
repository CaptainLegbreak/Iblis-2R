struct Element_140710B40
{
    void* pData;                            // 0x000
    unsigned long long nSize;               // 0x008
    unsigned long long nCapacity;           // 0x010
    unsigned char inlineBuffer[0xB80];      // 0x018
};

void sub_000000014070EED0(Element_140710B40* pDest, Element_140710B40* pSrc); // 0x000000014070EED0

// Constructs each destination element from the matching source element and returns the end.
// 0x0000000140710B40
Element_140710B40* sub_0000000140710B40(void* pAllocator, Element_140710B40* pFirst, Element_140710B40* pLast, Element_140710B40* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        pDest->pData = pDest->inlineBuffer;
        pDest->nSize = 0;
        pDest->nCapacity = 0x8000000000000010ull;
        sub_000000014070EED0(pDest, pFirst);
    }
    return pDest;
}
