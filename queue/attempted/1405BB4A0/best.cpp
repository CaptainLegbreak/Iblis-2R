#include <new>
extern const void* const g_0000000141658BC0;   // 0x0000000141658BC0

// A small array with room for one 16-byte item inside itself: data, size, capacity (top bit: the inline room).
struct Value_1405BB4A0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x10];                     // 0x18

    Value_1405BB4A0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x8000000000000001ull;
    }
};
void sub_000000014057EC00(Value_1405BB4A0* pDst, Value_1405BB4A0* pSrc);   // 0x000000014057EC00

struct Element_1405BB4A0
{
    const void* pVtbl;                      // 0x00
    Value_1405BB4A0 tValue;                 // 0x08

    Element_1405BB4A0(Element_1405BB4A0&& tOther)
    {
        pVtbl = tOther.pVtbl;
        tOther.pVtbl = g_0000000141658BC0;
        sub_000000014057EC00(&tValue, &tOther.tValue);
    }
};

// Moves a range of elements into uninitialised storage (std::_Uninitialized_move): each source keeps the base vtable.
// 0x00000001405BB4A0
Element_1405BB4A0* sub_00000001405BB4A0(void* pAllocator, Element_1405BB4A0* pFirst, Element_1405BB4A0* pLast, Element_1405BB4A0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        new (pDest) Element_1405BB4A0(static_cast<Element_1405BB4A0&&>(*pFirst));
    }
    return pDest;
}
