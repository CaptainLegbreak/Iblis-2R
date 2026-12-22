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

struct Part_14061B3D0
{
    unsigned long long an00[3];             // 0x00

    Part_14061B3D0(const Part_14061B3D0& tOther);   // 0x000000014061DC10
};
Part_14061B3D0* sub_000000014061DB10(Part_14061B3D0* pTo, Part_14061B3D0* pFrom);   // 0x000000014061DB10

struct Entry_14061D1E0
{
    struct Key { unsigned long long a; unsigned long long b; Key(const Key& o) : a(o.a), b(o.b) {} } t00;   // 0x00
    union { Part_14061B3D0 t10; };                  // 0x10
    union { Part_14061B3D0 t28; };                  // 0x28

    __forceinline Entry_14061D1E0(Entry_14061D1E0&& o) : t00(o.t00)
    {
        sub_000000014061DB10(&t10, &o.t10);
        sub_000000014061DB10(&t28, &o.t28);
    }
    __forceinline Entry_14061D1E0(const Entry_14061D1E0& o) : t00(o.t00), t10(o.t10), t28(o.t28) {}
};
void sub_000000014061D1E0(Entry_14061D1E0* pFirst, Entry_14061D1E0* pLast);   // 0x000000014061D1E0

struct Vector_14061B3D0
{
    Entry_14061D1E0* pData;                         // 0x00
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
            Entry_14061D1E0* pNew = (Entry_14061D1E0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_14061D1E0), 0x10);
            Entry_14061D1E0* pOut = pNew;
            Entry_14061D1E0* pEnd = pData + nSize;
            for (Entry_14061D1E0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_14061D1E0(static_cast<Entry_14061D1E0&&>(*p));
            sub_000000014061D1E0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_14061D1E0& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x000000014061B3D0
void Vector_14061B3D0::PushBack(const Entry_14061D1E0& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_14061D1E0* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_14061D1E0(static_cast<const Entry_14061D1E0&>(pData[nIndex]));
    else
        new (pTo) Entry_14061D1E0(tValue);
    ++nSize;
}
