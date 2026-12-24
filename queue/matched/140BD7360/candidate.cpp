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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

template <class T> struct Optional_140BD7360
{
    union { T tValue; };
    bool bHasValue;

    Optional_140BD7360(Optional_140BD7360&& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            new (&tValue) T(static_cast<T&&>(o.tValue));
    }
    ~Optional_140BD7360()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

struct Value_140BD7360
{
    char ab000[0x130];                      // 0x000
    unsigned long long n130;                // 0x130

    Value_140BD7360(Value_140BD7360&& o);   // 0x0000000140BD6AB0
    ~Value_140BD7360();   // 0x0000000140B906B0
};
typedef Optional_140BD7360<Value_140BD7360> Entry_140BD7360;

struct Vector_140BD7360
{
    Entry_140BD7360* pData;                         // 0x00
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
            Entry_140BD7360* pNew = (Entry_140BD7360*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140BD7360), 8);
            Entry_140BD7360* pOut = pNew;
            Entry_140BD7360* pEnd = pData + nSize;
            for (Entry_140BD7360* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140BD7360(static_cast<Entry_140BD7360&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140BD7360* p = pData; p != pEnd; ++p)
                p->~Entry_140BD7360();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_140BD7360& EmplaceBack(Entry_140BD7360&& tValue);
};

// Appends an element and returns it.
// 0x0000000140BD7360
Entry_140BD7360& Vector_140BD7360::EmplaceBack(Entry_140BD7360&& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140BD7360* pTo = pData + nSize;
    new (pTo) Entry_140BD7360(static_cast<Entry_140BD7360&&>(tValue));
    ++nSize;
    return *pTo;
}
