struct Head_1405C0FD0
{
    char _unk0x00[0x58];
};

struct Vec2_1405C0FD0
{
    float x;
    float y;
};

struct Element_1405C0FD0
{
    Head_1405C0FD0 tHead;           // 0x00
    int n58;                        // 0x58
    Vec2_1405C0FD0 v5C;             // 0x5C
    int n64;                        // 0x64
};

void sub_000000014051EDB0(Head_1405C0FD0* pDest, const Head_1405C0FD0* pSource);   // 0x000000014051EDB0

// 0x00000001405C0FD0
Element_1405C0FD0* sub_00000001405C0FD0(void* pAllocator, const Element_1405C0FD0* pFirst, const Element_1405C0FD0* pLast, Element_1405C0FD0* pDest)
{
    for (; pFirst != pLast; ++pFirst)
    {
        Element_1405C0FD0* pOut = pDest++;
        sub_000000014051EDB0(&pOut->tHead, &pFirst->tHead);
        pOut->n58 = pFirst->n58;
        pOut->v5C = pFirst->v5C;
        pOut->n64 = pFirst->n64;
    }
    return pDest;
}
