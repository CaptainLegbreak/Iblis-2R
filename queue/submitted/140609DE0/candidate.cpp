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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct UniquePtr_140609DE0
{
    void* pObject;                          // 0x00

    UniquePtr_140609DE0(UniquePtr_140609DE0&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
};

struct String_1402A5050
{
    char ab00[0xB8];                        // 0x00

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};

struct Member_140609DE0
{
    char ab00[0x48];                        // 0x00

    Member_140609DE0(Member_140609DE0&& tOther);   // 0x00000001401B0520
};

struct Entry_1405B71B0
{
    int n00;                                // 0x000
    int n04;                                // 0x004
    int n08;                                // 0x008
    alignas(8) String_1402A5050 t10;        // 0x010
    alignas(8) Member_140609DE0 tC8;                // 0x0C8
    UniquePtr_140609DE0 t110;                       // 0x110

    Entry_1405B71B0(Entry_1405B71B0&&) = default;
};
void sub_00000001405B71B0(Entry_1405B71B0* pFirst, Entry_1405B71B0* pLast);   // 0x00000001405B71B0

struct Vector_0000000140609DE0
{
    Entry_1405B71B0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x0000000140609DE0
void Vector_0000000140609DE0::Reserve(unsigned long long nRequired)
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
        Entry_1405B71B0* pNew = (Entry_1405B71B0*)pfnAllocate(pAllocator, nNew * sizeof(Entry_1405B71B0), 16);
        Entry_1405B71B0* pOut = pNew;
        Entry_1405B71B0* pEnd = pData + nSize;
        for (Entry_1405B71B0* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Entry_1405B71B0(static_cast<Entry_1405B71B0&&>(*p));
        sub_00000001405B71B0(pData, pData + nSize);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
