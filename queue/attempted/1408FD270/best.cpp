// iblis: std:c++17
#include <atomic>
#include <new>
#include <utility>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_1408FD270
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_1408FD270() : bNotOwned(0), nCapacity(0), pData(nullptr), nSize(0) {}
    Array_1408FD270(Array_1408FD270&& tOther) : Array_1408FD270() { *this = static_cast<Array_1408FD270&&>(tOther); }
    Array_1408FD270& operator=(Array_1408FD270&& tOther);   // 0x00000001408FDCB0
};

struct Entry_1408FD270
{
    int n00;                                // 0x00
    Array_1408FD270 t08;                            // 0x08

    Entry_1408FD270(Entry_1408FD270&& o) : n00(o.n00), t08(static_cast<Array_1408FD270&&>(o.t08)) {}
};
void sub_00000001408B5140(Entry_1408FD270* pFirst, Entry_1408FD270* pLast);   // 0x00000001408B5140

struct Vector_1408FD270
{
    Entry_1408FD270* pData;                         // 0x00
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
            Entry_1408FD270* pNew = (Entry_1408FD270*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1408FD270), 0x10);
            Entry_1408FD270* pOut = pNew;
            Entry_1408FD270* pEnd = pData + nSize;
            for (Entry_1408FD270* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1408FD270(static_cast<Entry_1408FD270&&>(*p));
            sub_00000001408B5140(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_1408FD270& EmplaceBack(Entry_1408FD270&& tValue);
};

// Appends an element and returns it.
// 0x00000001408FD270
Entry_1408FD270& Vector_1408FD270::EmplaceBack(Entry_1408FD270&& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1408FD270* pTo = new (pData + nSize) Entry_1408FD270(static_cast<Entry_1408FD270&&>(tValue));
    ++nSize;
    return *pTo;
}
