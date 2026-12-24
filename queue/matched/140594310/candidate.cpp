#include <atomic>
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct UniquePtr_140594310
{
    void* pObject;                          // 0x00

    UniquePtr_140594310(UniquePtr_140594310&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
};

struct Member_140594310
{
    char ab00[0xB8];                        // 0x00

    Member_140594310(Member_140594310&& tOther);   // 0x000000014025D300
};

struct Entry_405975B0
{
    int n00;                                // 0x00
    bool b04;                               // 0x04
    int n08;                                // 0x08
    alignas(8) Member_140594310 t10;                // 0x10
    UniquePtr_140594310 tC8;                        // 0xC8

    Entry_405975B0(Entry_405975B0&&) = default;
};
void sub_0000000140528C80(Entry_405975B0* pFirst, Entry_405975B0* pLast);   // 0x0000000140528C80

struct Vector_0000000140594310
{
    Entry_405975B0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x0000000140594310
void Vector_0000000140594310::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Entry_405975B0* pNew = (Entry_405975B0*)pfnAllocate(pAllocator, nNew * sizeof(Entry_405975B0), 16);
        Entry_405975B0* pOut = pNew;
        Entry_405975B0* pEnd = pData + nSize;
        for (Entry_405975B0* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Entry_405975B0(static_cast<Entry_405975B0&&>(*p));
        sub_0000000140528C80(pData, pData + nSize);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
