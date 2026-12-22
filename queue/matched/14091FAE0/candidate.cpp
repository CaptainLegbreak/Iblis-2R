#include <tuple>
#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_14091FAE0
{
    std::tuple<float, int, int> t;          // 0x00

    Entry_14091FAE0(const Entry_14091FAE0& o) : t(o.t) {}
};

struct Vector_000000014091FAE0
{
    Entry_14091FAE0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x000000014091FAE0
void Vector_000000014091FAE0::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Entry_14091FAE0* pNew = (Entry_14091FAE0*)pfnAllocate(pAllocator, nNew * sizeof(Entry_14091FAE0), 16);
        Entry_14091FAE0* pOut = pNew;
        Entry_14091FAE0* pEnd = pData + nSize;
        for (Entry_14091FAE0* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Entry_14091FAE0(*p);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
