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

struct Value_140C502F0
{
    unsigned long long an000[0x220 / 8];     // 0x000

    Value_140C502F0(Value_140C502F0&& tOther);   // 0x0000000140C520F0
    ~Value_140C502F0();   // 0x0000000140C0B450
};

// A value that may be missing.
struct Entry_140C502F0
{
    alignas(8) char aStorage[sizeof(Value_140C502F0)];   // 0x000
    bool bHasValue;                         // 0x220

    Value_140C502F0& Value() { return *(Value_140C502F0*)aStorage; }
    Entry_140C502F0() : bHasValue(false) {}
    Entry_140C502F0(Entry_140C502F0&& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            new (aStorage) Value_140C502F0(static_cast<Value_140C502F0&&>(o.Value()));
    }
    ~Entry_140C502F0()
    {
        if (bHasValue)
            Value().~Value_140C502F0();
        bHasValue = false;
    }
};

// A growable array with room for 220 elements inside it.
struct Allocator_140C502F0
{
    void* pUnused;
    __forceinline void* Allocate(unsigned long long n, unsigned long long nAlignment) const { return Allocator_140C502F0().Allocate(n, nAlignment); }
    __forceinline void Free(void* p) const { sub_0000000140BB4BD0()->Free(p); }
};

struct Items_140C502F0
{
    Entry_140C502F0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long aLocal[220 * sizeof(Entry_140C502F0) / 8];   // 0x18

    __forceinline Items_140C502F0()
    {
        nSize = 0;
        pData = (Entry_140C502F0*)aLocal;
        nCapacity = 220;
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
            Entry_140C502F0* pNew = (Entry_140C502F0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140C502F0), 8);
            Entry_140C502F0* pOut = pNew;
            Entry_140C502F0* pEnd = pData + nSize;
            for (Entry_140C502F0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140C502F0(static_cast<Entry_140C502F0&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140C502F0* p = pData; p != pEnd; ++p)
                p->~Entry_140C502F0();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                Allocator_140C502F0().Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void EmplaceBack(Entry_140C502F0&& tValue)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (pData + nSize) Entry_140C502F0(static_cast<Entry_140C502F0&&>(tValue));
        ++nSize;
    }
};

struct Indices_140C502F0
{
    unsigned long long* pData;              // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long aLocal[220];          // 0x18

    __forceinline Indices_140C502F0()
    {
        nSize = 0;
        pData = aLocal;
        nCapacity = 220;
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

// A pool of 220 values: the slots, and the numbers of the free ones.
struct Pool_140C502F0
{
    Items_140C502F0 tItems;
    Indices_140C502F0 tFree;

    Pool_140C502F0();
};

// 0x0000000140C502F0
Pool_140C502F0::Pool_140C502F0()
{
    for (unsigned long long i = 0; i < 220; ++i)
    {
        tFree.PushBack(i);
        alignas(16) Entry_140C502F0 tEmpty;
        tItems.EmplaceBack(static_cast<Entry_140C502F0&&>(tEmpty));
    }
}
