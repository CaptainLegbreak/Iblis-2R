// Copies the elements of [pFirst, pLast) to pDest (0x150-byte elements: a pointer and a 0x140-byte block) and
// returns the end of the destination.
struct __declspec(align(16)) Block_000000014099FFA0
{
    unsigned char aBytes[0x140];
};

struct Element_000000014099FFA0
{
    void* p00;                          // 0x00
    Block_000000014099FFA0 tBlock;      // 0x10

    Element_000000014099FFA0& operator=(const Element_000000014099FFA0& tOther)
    {
        p00 = tOther.p00;
        tBlock = tOther.tBlock;
        return *this;
    }
};

// 0x000000014099FFA0
Element_000000014099FFA0* sub_000000014099FFA0(const Element_000000014099FFA0* pFirst, const Element_000000014099FFA0* pLast, Element_000000014099FFA0* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        *pDest = *pFirst;
    return pDest;
}
