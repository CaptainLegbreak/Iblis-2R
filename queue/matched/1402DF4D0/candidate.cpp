// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Copies a variant's value for one alternative (both alternatives share one body).
struct Visitor_1402DF4D0
{
};
void sub_00000001402DFAF0(Visitor_1402DF4D0* pVisitor, void* pTo, const void* pFrom);   // 0x00000001402DFAF0
// iblis: differs the same object seen through this vector element
void sub_00000001402DFAF0_Second(Visitor_1402DF4D0* pVisitor, void* pTo, const void* pFrom);   // 0x00000001402DFAF0
// iblis: differs the same object seen through this vector element

// A variant of two 8-byte alternatives.
struct Entry_1402DF4D0
{
    unsigned long long nValue;              // 0x00
    unsigned long long nIndex;              // 0x08

    Entry_1402DF4D0(const Entry_1402DF4D0& o, Visitor_1402DF4D0* pVisitor) : nIndex(~0ull)
    {
        if (o.nIndex != ~0ull)
        {
            void (*apfn[])(Visitor_1402DF4D0*, void*, const void*) = { sub_00000001402DFAF0, sub_00000001402DFAF0_Second };
            apfn[o.nIndex](pVisitor, this, &o);
            nIndex = o.nIndex;
        }
    }
};

// The growable array's storage: its capacity's top bit is set while the array doesn't own the storage.
struct Vector_1402DF4D0
{
    Entry_1402DF4D0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
extern Vector_1402DF4D0 g_0000000141E15508;   // 0x0000000141E15508
// iblis: differs the same object seen through this vector element

// Grows the global array to hold at least nRequired elements. LTCG replaced the array parameter by the global; the empty
// visitor shares its home slot.
// 0x00000001402DF4D0
void sub_00000001402DF4D0(void* pThis, unsigned long long nRequired)
{
    Vector_1402DF4D0& tVector = g_0000000141E15508;
    if (nRequired > tVector.nCapacity)
    {
        unsigned long long nNew = tVector.nCapacity + tVector.nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        tVector.nCapacity = nNew;
        Entry_1402DF4D0* pNew = (Entry_1402DF4D0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1402DF4D0), 0x10);
        Entry_1402DF4D0* pOut = pNew;
        Entry_1402DF4D0* pEnd = tVector.pData + tVector.nSize;
        for (Entry_1402DF4D0* p = tVector.pData; p != pEnd; ++pOut, ++p)
            new (pOut) Entry_1402DF4D0(*p, (Visitor_1402DF4D0*)&pThis);
        if (!tVector.bNotOwned)
        {
            void* pMemory = tVector.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        tVector.pData = pNew;
        tVector.bNotOwned = 0;
    }
}
