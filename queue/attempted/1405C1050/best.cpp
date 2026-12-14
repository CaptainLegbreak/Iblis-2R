// Copies the 0x70-byte elements of [pFirst, pLast) into the storage at pDest and returns the end of the
// copies. The first 0x58 bytes are copied by sub_000000014051EDB0, the rest member by member.
struct Inner_1405C1050
{
    unsigned char aData[0x58];
};
void sub_000000014051EDB0(Inner_1405C1050* pThis, const Inner_1405C1050* pOther);   // 0x000000014051EDB0

struct Vector2_1405C1050
{
    float fX;
    float fY;
};

struct Element_1405C1050
{
    Inner_1405C1050 tInner;                 // 0x00
    int nValue58;                           // 0x58
    Vector2_1405C1050 tValue5C;             // 0x5C
    int nValue64;                           // 0x64
    bool bValue68;                          // 0x68
    char pad69[0x70 - 0x69];

};

// 0x00000001405C1050
Element_1405C1050* sub_00000001405C1050(void* pAllocator, Element_1405C1050* pFirst, Element_1405C1050* pLast, Element_1405C1050* pDest)
{
    for (; pFirst != pLast; ++pFirst)
    {
        Element_1405C1050* pTo = pDest++;
        sub_000000014051EDB0(&pTo->tInner, &pFirst->tInner);
        pTo->nValue58 = pFirst->nValue58;
        pTo->tValue5C = pFirst->tValue5C;
        pTo->nValue64 = pFirst->nValue64;
        pTo->bValue68 = pFirst->bValue68;
    }
    return pDest;
}
