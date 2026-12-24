struct GlobalAllocator_14092CEC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct alignas(16) ElementData_14092CEC0
{
    char aData[0x140];
};

struct Element_14092CEC0
{
    void* p00;                         // 0x00
    ElementData_14092CEC0 tData;       // 0x10
};

extern Element_14092CEC0* g_0000000141D63278;   // 0x0000000141D63278
extern unsigned long long g_0000000141D63280;   // 0x0000000141D63280
extern long long g_0000000141D63288;   // 0x0000000141D63288

void* sub_000000014092D280(void* pTable, unsigned long long nMinimum);   // 0x000000014092D280
__declspec(noinline) static Element_14092CEC0* sub_000000014092D360(Element_14092CEC0* pBegin, Element_14092CEC0* pEnd, Element_14092CEC0* pDest);

// Copies [pBegin, pEnd) to pDest; returns the end of the copy.
// 0x000000014092D360
static Element_14092CEC0* sub_000000014092D360(Element_14092CEC0* pBegin, Element_14092CEC0* pEnd, Element_14092CEC0* pDest)
{
    for (; pBegin != pEnd; ++pDest, ++pBegin)
    {
        pDest->p00 = pBegin->p00;
        pDest->tData = pBegin->tData;
    }
    return pDest;
}

// Grows the global array to at least nCapacity: moves the elements to a new block and frees the old one if it owns it.
// 0x000000014092CEC0
void sub_000000014092CEC0(void* pThis, unsigned long long nCapacity)
{
    if (nCapacity <= (unsigned long long)(g_0000000141D63288 & 0x7FFFFFFFFFFFFFFF))
        return;
    Element_14092CEC0* pNew = ((Element_14092CEC0*)sub_000000014092D280(pThis, nCapacity));
    sub_000000014092D360(g_0000000141D63278, g_0000000141D63278 + g_0000000141D63280, pNew);
    if (g_0000000141D63288 >= 0 && g_0000000141D63278)
        reinterpret_cast<GlobalAllocator_14092CEC0*>(&g_0000000141C1DCD0)->Free(g_0000000141D63278);
    g_0000000141D63278 = pNew;
    g_0000000141D63288 &= 0x7FFFFFFFFFFFFFFF;
}
