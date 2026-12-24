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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Value_140BD5420
{
    unsigned long long an000[0xDA8 / 8];     // 0x000

    Value_140BD5420(Value_140BD5420&& tOther);   // 0x0000000140B94DF0
    ~Value_140BD5420();   // 0x0000000140B905F0
};

// A value that may be missing.
struct Entry_140BD5420
{
    alignas(8) char aStorage[sizeof(Value_140BD5420)];   // 0x000
    bool bHasValue;                         // 0xDA8

    Value_140BD5420& Value() { return *(Value_140BD5420*)aStorage; }
    Entry_140BD5420() : bHasValue(false) {}
    Entry_140BD5420(Entry_140BD5420&& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            new (aStorage) Value_140BD5420(static_cast<Value_140BD5420&&>(o.Value()));
    }
    ~Entry_140BD5420()
    {
        if (bHasValue)
            Value().~Value_140BD5420();
        bHasValue = false;
    }
};

// A growable array with room for 1238 elements inside it.
struct Allocator_140BD5420
{
    void* pUnused;
    __forceinline void* Allocate(unsigned long long n, unsigned long long nAlignment) const { return Allocator_140BD5420().Allocate(n, nAlignment); }
    __forceinline void Free(void* p) const { sub_0000000140B3AC60()->Free(p); }
};

struct Items_140BD5420
{
    Entry_140BD5420* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long aLocal[1238 * sizeof(Entry_140BD5420) / 8];   // 0x18

    __forceinline Items_140BD5420()
    {
        nSize = 0;
        pData = (Entry_140BD5420*)aLocal;
        nCapacity = 1238;
        bNotOwned = 1;
    }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + (nCapacity + nCapacity / 2 >= nRequired ? nCapacity / 2 : nRequired - nCapacity);
            nCapacity = nNew;
            Entry_140BD5420* pNew = (Entry_140BD5420*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140BD5420), 8);
            Entry_140BD5420* pOut = pNew;
            Entry_140BD5420* pEnd = pData + nSize;
            for (Entry_140BD5420* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140BD5420(static_cast<Entry_140BD5420&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140BD5420* p = pData; p != pEnd; ++p)
                p->~Entry_140BD5420();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                Allocator_140BD5420().Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void EmplaceBack(Entry_140BD5420&& tValue)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (pData + nSize) Entry_140BD5420(static_cast<Entry_140BD5420&&>(tValue));
        ++nSize;
    }
};

struct Indices_140BD5420
{
    unsigned long long* pData;              // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long aLocal[1238];          // 0x18

    __forceinline Indices_140BD5420()
    {
        nSize = 0;
        pData = aLocal;
        nCapacity = 1238;
        bNotOwned = 1;
    }
    void Reserve(unsigned long long nRequired);   // 0x000000014081A580
    __forceinline void PushBack(unsigned long long n)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        pData[nSize] = n;
        ++nSize;
    }
};

// A pool of 1238 values: the slots, and the numbers of the free ones.
struct Pool_140BD5420
{
    Items_140BD5420 tItems;
    Indices_140BD5420 tFree;

    Pool_140BD5420();
};

// 0x0000000140BD5420
Pool_140BD5420::Pool_140BD5420()
{
    for (unsigned long long i = 0; i < 1238; ++i)
    {
        tFree.PushBack(i);
        alignas(16) Entry_140BD5420 tEmpty;
        tItems.EmplaceBack(static_cast<Entry_140BD5420&&>(tEmpty));
    }
}
