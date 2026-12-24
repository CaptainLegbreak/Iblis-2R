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

struct Part_1405AB9E0;
Part_1405AB9E0* Array_1405AE1B0(Part_1405AB9E0* pTo, Part_1405AB9E0* pFrom);   // 0x00000001405AE1B0
// iblis: differs the same object seen through this vector element
void* Array_1405AE2B0(void* pTo, const void* pFrom);   // 0x00000001405AE2B0
// iblis: differs the same object seen through this vector element
struct Part_1405AB9E0
{
    unsigned long long an00[3];             // 0x00

    __forceinline Part_1405AB9E0(Part_1405AB9E0&& o) { Array_1405AE1B0(this, &o); }
    __forceinline Part_1405AB9E0(const Part_1405AB9E0& o) { Array_1405AE2B0(this, &o); }
};
struct Part00_1_1405AB9E0
{
    unsigned long long n00;   // 0x00
    unsigned long long n08;   // 0x08

    __forceinline Part00_1_1405AB9E0(const Part00_1_1405AB9E0& o) : n00(o.n00), n08(o.n08) {}
    __forceinline Part00_1_1405AB9E0(Part00_1_1405AB9E0&& o) : n00(o.n00), n08(o.n08) {}
};
struct Part00_2_1405AB9E0
{
    Part00_1_1405AB9E0 t00;   // 0x00
    Part_1405AB9E0 t10;   // 0x10
    Part_1405AB9E0 t28;   // 0x28

    __forceinline Part00_2_1405AB9E0(const Part00_2_1405AB9E0& o) : t00(o.t00), t10(o.t10), t28(o.t28) {}
    __forceinline Part00_2_1405AB9E0(Part00_2_1405AB9E0&& o) : t00(static_cast<Part00_1_1405AB9E0&&>(o.t00)), t10(static_cast<Part_1405AB9E0&&>(o.t10)), t28(static_cast<Part_1405AB9E0&&>(o.t28)) {}
};
struct Entry_1405AD7F0
{
    Part00_2_1405AB9E0 t00;   // 0x00
    bool b40;   // 0x40

    __forceinline Entry_1405AD7F0(const Entry_1405AD7F0& o) : t00(o.t00), b40(o.b40) {}
    __forceinline Entry_1405AD7F0(Entry_1405AD7F0&& o) : t00(static_cast<Part00_2_1405AB9E0&&>(o.t00)), b40(o.b40) {}
};
void sub_00000001405AD7F0(Entry_1405AD7F0* pFirst, Entry_1405AD7F0* pLast);   // 0x00000001405AD7F0

struct Vector_1405AB9E0
{
    Entry_1405AD7F0* pData;                         // 0x00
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
            Entry_1405AD7F0* pNew = (Entry_1405AD7F0*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1405AD7F0), 0x10);
            Entry_1405AD7F0* pOut = pNew;
            Entry_1405AD7F0* pEnd = pData + nSize;
            for (Entry_1405AD7F0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1405AD7F0(static_cast<Entry_1405AD7F0&&>(*p));
            sub_00000001405AD7F0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_1405AD7F0& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x00000001405AB9E0
void Vector_1405AB9E0::PushBack(const Entry_1405AD7F0& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1405AD7F0* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_1405AD7F0(static_cast<const Entry_1405AD7F0&>(pData[nIndex]));
    else
        new (pTo) Entry_1405AD7F0(tValue);
    ++nSize;
}
