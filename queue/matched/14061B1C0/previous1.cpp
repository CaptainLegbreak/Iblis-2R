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

struct Part_14061B1C0;
Part_14061B1C0* sub_000000014061DB10(Part_14061B1C0* pTo, Part_14061B1C0* pFrom);   // 0x000000014061DB10
// iblis: differs the same object seen through this vector element
void* Array_14061DC10(void* pTo, const void* pFrom);   // 0x000000014061DC10
// iblis: differs the same object seen through this vector element
struct Part_14061B1C0
{
    unsigned long long an00[3];             // 0x00

    __forceinline Part_14061B1C0(Part_14061B1C0&& o) { sub_000000014061DB10(this, &o); }
    __forceinline Part_14061B1C0(const Part_14061B1C0& o) { Array_14061DC10(this, &o); }
};
struct Part00_1_14061B1C0
{
    unsigned long long n00;   // 0x00
    unsigned long long n08;   // 0x08

    __forceinline Part00_1_14061B1C0(const Part00_1_14061B1C0& o) : n00(o.n00), n08(o.n08) {}
    __forceinline Part00_1_14061B1C0(Part00_1_14061B1C0&& o) : n00(o.n00), n08(o.n08) {}
};
struct Part00_2_14061B1C0
{
    Part00_1_14061B1C0 t00;   // 0x00
    Part_14061B1C0 t10;   // 0x10
    Part_14061B1C0 t28;   // 0x28

    __forceinline Part00_2_14061B1C0(const Part00_2_14061B1C0& o) : t00(o.t00), t10(o.t10), t28(o.t28) {}
    __forceinline Part00_2_14061B1C0(Part00_2_14061B1C0&& o) : t00(static_cast<Part00_1_14061B1C0&&>(o.t00)), t10(static_cast<Part_14061B1C0&&>(o.t10)), t28(static_cast<Part_14061B1C0&&>(o.t28)) {}
};
struct Entry_14061D150
{
    Part00_2_14061B1C0 t00;   // 0x00
    bool b40;   // 0x40

    __forceinline Entry_14061D150(const Entry_14061D150& o) : t00(o.t00), b40(o.b40) {}
    __forceinline Entry_14061D150(Entry_14061D150&& o) : t00(static_cast<Part00_2_14061B1C0&&>(o.t00)), b40(o.b40) {}
};
void sub_000000014061D150(Entry_14061D150* pFirst, Entry_14061D150* pLast);   // 0x000000014061D150

struct Vector_14061B1C0
{
    Entry_14061D150* pData;                         // 0x00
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
            Entry_14061D150* pNew = (Entry_14061D150*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_14061D150), 0x10);
            Entry_14061D150* pOut = pNew;
            Entry_14061D150* pEnd = pData + nSize;
            for (Entry_14061D150* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_14061D150(static_cast<Entry_14061D150&&>(*p));
            sub_000000014061D150(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_14061D150& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x000000014061B1C0
void Vector_14061B1C0::PushBack(const Entry_14061D150& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_14061D150* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_14061D150(static_cast<const Entry_14061D150&>(pData[nIndex]));
    else
        new (pTo) Entry_14061D150(tValue);
    ++nSize;
}
