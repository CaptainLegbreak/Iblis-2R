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

struct Value_140C50860
{
    unsigned long long an000[0xDA8 / 8];     // 0x000

    Value_140C50860(Value_140C50860&& tOther);   // 0x0000000140C0FAB0
    ~Value_140C50860();   // 0x0000000140C0B2C0
};

// A value that may be missing.
struct Entry_140C50860
{
    alignas(8) char aStorage[sizeof(Value_140C50860)];   // 0x000
    bool bHasValue;                         // 0xDA8

    Value_140C50860& Value() { return *(Value_140C50860*)aStorage; }
    Entry_140C50860() : bHasValue(false) {}
    Entry_140C50860(Entry_140C50860&& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            new (aStorage) Value_140C50860(static_cast<Value_140C50860&&>(o.Value()));
    }
    ~Entry_140C50860()
    {
        if (bHasValue)
            Value().~Value_140C50860();
        bHasValue = false;
    }
};

// A growable array with room for 1238 elements inside it.
struct Allocator_140C50860
{
    void* pUnused;
    __forceinline void* Allocate(unsigned long long n, unsigned long long nAlignment) const { return Allocator_140C50860().Allocate(n, nAlignment); }
    __forceinline void Free(void* p) const { sub_0000000140BB4BD0()->Free(p); }
};

struct Items_140C50860
{
    Entry_140C50860* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long aLocal[1238 * sizeof(Entry_140C50860) / 8];   // 0x18

    __forceinline Items_140C50860()
    {
        nSize = 0;
        pData = (Entry_140C50860*)aLocal;
        nCapacity = 1238;
        bNotOwned = 1;
    }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_140C50860* pNew = (Entry_140C50860*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140C50860), 8);
            Entry_140C50860* pOut = pNew;
            Entry_140C50860* pEnd = pData + nSize;
            for (Entry_140C50860* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140C50860(static_cast<Entry_140C50860&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140C50860* p = pData; p != pEnd; ++p)
                p->~Entry_140C50860();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                Allocator_140C50860().Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void EmplaceBack(Entry_140C50860&& tValue)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (pData + nSize) Entry_140C50860(static_cast<Entry_140C50860&&>(tValue));
        ++nSize;
    }
};

struct Indices_140C50860
{
    unsigned long long* pData;              // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long aLocal[1238];          // 0x18

    __forceinline Indices_140C50860()
    {
        nSize = 0;
        pData = aLocal;
        nCapacity = 1238;
        bNotOwned = 1;
    }
    void Reserve(unsigned long long nRequired);   // 0x000000014088B980
    __forceinline void PushBack(unsigned long long n)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        pData[nSize] = n;
        ++nSize;
    }
};

// A pool of 1238 values: the slots, and the numbers of the free ones.
struct Pool_140C50860
{
    Items_140C50860 tItems;
    Indices_140C50860 tFree;

    Pool_140C50860();
};

// 0x0000000140C50860
Pool_140C50860::Pool_140C50860()
{
    for (unsigned long long i = 0; i < 1238; ++i)
    {
        tFree.PushBack(i);
        alignas(16) Entry_140C50860 tEmpty;
        tItems.EmplaceBack(static_cast<Entry_140C50860&&>(tEmpty));
    }
}
