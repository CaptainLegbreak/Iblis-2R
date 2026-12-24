// Copies the elements of [pFirst, pLast) to pDest (0x150-byte elements: a pointer and a 0x140-byte block) and
// returns the end of the destination.
struct __declspec(align(16)) Block_000000014092D360
{
    unsigned char aBytes[0x140];
};

struct Element_000000014092D360
{
    void* p00;                          // 0x00
    Block_000000014092D360 tBlock;      // 0x10

    Element_000000014092D360& operator=(const Element_000000014092D360& tOther)
    {
        p00 = tOther.p00;
        tBlock = tOther.tBlock;
        return *this;
    }
};

// 0x000000014092D360
Element_000000014092D360* sub_000000014092D360(const Element_000000014092D360* pFirst, const Element_000000014092D360* pLast, Element_000000014092D360* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        *pDest = *pFirst;
    return pDest;
}
