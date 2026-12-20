#include <new>

struct IAllocator_415AEB00;
struct IAllocatorVtbl_415AEB00
{
    void* pSlots[2];
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_415AEB00* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_00000001417CC910[];   // 0x00000001417CC910

// The protobuf message of 0x1410ED3D0.
struct Value_1410ED3D0
{
    void** pVtable;     // 0x00
    void* p08;          // 0x08
    void* p10;          // 0x10
    void* p18;          // 0x18
    void* p20;          // 0x20

    Value_1410ED3D0() : pVtable(g_00000001417CC910), p08(0), p10(0), p18(0), p20(0) {}
    Value_1410ED3D0(const Value_1410ED3D0& tFrom);
};

void sub_00000001411943E0(Value_1410ED3D0* pTo, const Value_1410ED3D0* pFrom);   // 0x00000001411943E0

inline Value_1410ED3D0::Value_1410ED3D0(const Value_1410ED3D0& tFrom)
    : pVtable(g_00000001417CC910), p08(0), p10(0), p18(0), p20(0)
{
    sub_00000001411943E0(this, &tFrom);
}

struct ValueSpan_1410EE5F0
{
    const Value_1410ED3D0* pData;
    unsigned long long nCount;
};

struct ValueVector_1410EE5F0
{
    Value_1410ED3D0* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ValueVector_1410EE5F0(const ValueSpan_1410EE5F0& tValues);
};

// Copies the messages of the span into new storage of exactly that size.
// 0x00000001410EE5F0
ValueVector_1410EE5F0::ValueVector_1410EE5F0(const ValueSpan_1410EE5F0& tValues)
    : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
{
    const Value_1410ED3D0* pFirst = tValues.pData;
    const Value_1410ED3D0* pLast = tValues.pData + tValues.nCount;
    unsigned long long nCount = pLast - pFirst;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
        (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
    Value_1410ED3D0* pDest = (Value_1410ED3D0*)pfnAllocate(pAllocator, nCount * sizeof(Value_1410ED3D0), 16);
    pData = pDest;
    nCapacity = nCount;
    bNotOwned = 0;
    for (Value_1410ED3D0* pEnd = pDest + nCount; pDest != pEnd; ++pDest, ++pFirst)
        new (pDest) Value_1410ED3D0(*pFirst);
    nSize = nCount;
}
