struct GlobalAllocator_14099FB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct alignas(16) ElementData_14099FB00
{
    char aData[0x140];
};

struct Element_14099FB00
{
    void* p00;                         // 0x00
    ElementData_14099FB00 tData;       // 0x10
};

extern Element_14099FB00* g_0000000141E52500;   // 0x0000000141E52500
// iblis: differs the array's data pointer, typed by its 0x150-byte elements (the other unit only frees it)
extern unsigned long long g_0000000141E52508;   // 0x0000000141E52508
extern long long g_0000000141E52510;   // 0x0000000141E52510

void* sub_000000014099FEC0(void* pTable, unsigned long long nMinimum);   // 0x000000014099FEC0
__declspec(noinline) static Element_14099FB00* sub_000000014099FFA0(Element_14099FB00* pBegin, Element_14099FB00* pEnd, Element_14099FB00* pDest);

// Copies [pBegin, pEnd) to pDest; returns the end of the copy.
// 0x000000014099FFA0
static Element_14099FB00* sub_000000014099FFA0(Element_14099FB00* pBegin, Element_14099FB00* pEnd, Element_14099FB00* pDest)
{
    for (; pBegin != pEnd; ++pDest, ++pBegin)
    {
        pDest->p00 = pBegin->p00;
        pDest->tData = pBegin->tData;
    }
    return pDest;
}

// Grows the global array to at least nCapacity: moves the elements to a new block and frees the old one if it owns it.
// 0x000000014099FB00
void sub_000000014099FB00(void* pThis, unsigned long long nCapacity)
{
    if (nCapacity <= (unsigned long long)(g_0000000141E52510 & 0x7FFFFFFFFFFFFFFF))
        return;
    Element_14099FB00* pNew = ((Element_14099FB00*)sub_000000014099FEC0(pThis, nCapacity));
    sub_000000014099FFA0(g_0000000141E52500, g_0000000141E52500 + g_0000000141E52508, pNew);
    if (g_0000000141E52510 >= 0 && g_0000000141E52500)
        reinterpret_cast<GlobalAllocator_14099FB00*>(&g_0000000141D0CEA0)->Free(g_0000000141E52500);
    g_0000000141E52500 = pNew;
    g_0000000141E52510 &= 0x7FFFFFFFFFFFFFFF;
}
