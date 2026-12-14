struct Element_14083B080
{
    void* pData;                            // 0x000
    unsigned long long nSize;               // 0x008
    unsigned long long nCapacity;           // 0x010
    unsigned char inlineBuffer[0x80];      // 0x018
};

void sub_000000014057EA60(Element_14083B080* pDest, Element_14083B080* pSrc); // 0x000000014057EA60

// Constructs each destination element from the matching source element and returns the end.
// 0x000000014083B080
Element_14083B080* sub_000000014083B080(void* pAllocator, Element_14083B080* pFirst, Element_14083B080* pLast, Element_14083B080* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        pDest->pData = pDest->inlineBuffer;
        pDest->nSize = 0;
        pDest->nCapacity = 0x8000000000000010ull;
        sub_000000014057EA60(pDest, pFirst);
    }
    return pDest;
}
