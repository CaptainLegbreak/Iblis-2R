// iblis: std:c++17
// Grows a vector of 0x30-byte entries to hold at least nCount: new capacity max(nCount, capacity * 3 / 2), entries
// copied into a block from the process allocator, the old block freed when the vector owned it.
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

struct Inner_14091F9A0
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;
    void* p20;
    Inner_14091F9A0(const Inner_14091F9A0& o) : p00(o.p00), p08(o.p08), p10(o.p10), p18(o.p18), p20(o.p20) {}
};

struct Entry_14091F9A0
{
    void* p00;                              // 0x00
    Inner_14091F9A0 tInner;                 // 0x08
    Entry_14091F9A0(const Entry_14091F9A0& o) : p00(o.p00), tInner(o.tInner) {}
};

struct Vector_14091F9A0
{
    Entry_14091F9A0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void Reserve(unsigned long long nCount);
};

// 0x000000014091F9A0
void Vector_14091F9A0::Reserve(unsigned long long nCount)
{
    if (nCount > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nCount)
            nNew = nCount;
        nCapacity = nNew;
        Entry_14091F9A0* pNew = (Entry_14091F9A0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_14091F9A0), 0x10);
        Entry_14091F9A0* pOut = pNew;
        Entry_14091F9A0* pEnd = pData + nSize;
        for (Entry_14091F9A0* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Entry_14091F9A0(*p);
        if (!bFixed)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bFixed = 0;
    }
}
