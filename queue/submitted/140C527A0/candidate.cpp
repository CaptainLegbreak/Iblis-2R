// iblis: std:c++17
#include <atomic>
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

template <class T> struct Optional_140C527A0
{
    union { T tValue; };
    bool bHasValue;

    Optional_140C527A0(Optional_140C527A0&& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            new (&tValue) T(static_cast<T&&>(o.tValue));
    }
    ~Optional_140C527A0()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

struct Value_140C527A0
{
    char ab000[0x130];                      // 0x000
    unsigned long long n130;                // 0x130

    Value_140C527A0(Value_140C527A0&& o);   // 0x0000000140C51EF0
    ~Value_140C527A0();   // 0x0000000140C0B380
};
typedef Optional_140C527A0<Value_140C527A0> Entry_140C527A0;

struct Vector_140C527A0
{
    Entry_140C527A0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_140C527A0* pNew = (Entry_140C527A0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140C527A0), 8);
            Entry_140C527A0* pOut = pNew;
            Entry_140C527A0* pEnd = pData + nSize;
            for (Entry_140C527A0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140C527A0(static_cast<Entry_140C527A0&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140C527A0* p = pData; p != pEnd; ++p)
                p->~Entry_140C527A0();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_140C527A0& EmplaceBack(Entry_140C527A0&& tValue);
};

// Appends an element and returns it.
// 0x0000000140C527A0
Entry_140C527A0& Vector_140C527A0::EmplaceBack(Entry_140C527A0&& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140C527A0* pTo = pData + nSize;
    new (pTo) Entry_140C527A0(static_cast<Entry_140C527A0&&>(tValue));
    ++nSize;
    return *pTo;
}
