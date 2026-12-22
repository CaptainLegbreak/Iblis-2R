// iblis: std:c++17
#include <atomic>
#include <new>
#include <tuple>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Head_1403395C0
{
    int an00[4];                            // 0x00
};

struct Object_1403395C0;
Object_1403395C0* sub_00000001402C8100(Object_1403395C0* pTo, const Object_1403395C0& tFrom);   // 0x00000001402C8100
Object_1403395C0* sub_00000001402C8000(Object_1403395C0* pTo, const Object_1403395C0& tFrom);   // 0x00000001402C8000

struct Object_1403395C0
{
    unsigned long long an000[0x770 / 8];    // 0x000

    Object_1403395C0(Object_1403395C0&& o) { sub_00000001402C8100(this, o); }
    Object_1403395C0(const Object_1403395C0& o) { sub_00000001402C8000(this, o); }
    ~Object_1403395C0();   // 0x0000000140087380
};

struct Pair_1403395C0
{
    int an00[2];                            // 0x00

    Pair_1403395C0(const Pair_1403395C0& o)
    {
        const int* pFrom = o.an00;
        for (int* pTo = an00; pTo != an00 + 2; ++pTo, ++pFrom)
            *pTo = *pFrom;
    }
};

struct Entry_1403395C0
{
    Head_1403395C0 t00;                             // 0x000
    Object_1403395C0 t10;                           // 0x010
    bool b780;                              // 0x780
    Pair_1403395C0 t784;                            // 0x784

    Entry_1403395C0(Entry_1403395C0&& o) = default;
    Entry_1403395C0(const Entry_1403395C0& o) = default;
};

struct Vector_1403395C0
{
    Entry_1403395C0* pData;                         // 0x00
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
            Entry_1403395C0* pNew = (Entry_1403395C0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1403395C0), 0x10);
            Entry_1403395C0* pOut = pNew;
            Entry_1403395C0* pEnd = pData + nSize;
            for (Entry_1403395C0* p = pData; p != pEnd; ++p, ++pOut)
                new (pOut) Entry_1403395C0(static_cast<Entry_1403395C0&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1403395C0* p = pData; p != pEnd; ++p)
                p->~Entry_1403395C0();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_1403395C0& EmplaceBack(const Entry_1403395C0& tValue);
};

// Appends an element and returns it.
// 0x00000001403395C0
Entry_1403395C0& Vector_1403395C0::EmplaceBack(const Entry_1403395C0& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1403395C0* pTo = pData + nSize;
    new (pTo) Entry_1403395C0(tValue);
    ++nSize;
    return *pTo;
}
