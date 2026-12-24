// iblis: std:c++17
// Grows a vector of 0x30-byte entries (a string and a 64-bit value) to hold at least nCount: new capacity
// max(nCount, capacity * 3 / 2), entries moved into a block from the process allocator, the old ones destroyed and
// their block freed when the vector owned it.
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
    ~String_000000014005D040()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Entry_140C00160
{
    String_000000014005D040 tName;              // 0x00
    unsigned long long nValue;                  // 0x28

    Entry_140C00160(Entry_140C00160&& other) : tName(std::move(other.tName)), nValue(other.nValue) {}
};

struct Vector_140C00160
{
    Entry_140C00160* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void Reserve(unsigned long long nCount);
};

// 0x0000000140C00160
void Vector_140C00160::Reserve(unsigned long long nCount)
{
    if (nCount > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nCount)
            nNew = nCount;
        nCapacity = nNew;
        Entry_140C00160* pNew = (Entry_140C00160*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140C00160), 0x10);
        Entry_140C00160* pOut = pNew;
        Entry_140C00160* pEnd = pData + nSize;
        for (Entry_140C00160* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Entry_140C00160(std::move(*p));
        pEnd = pData + nSize;
        for (Entry_140C00160* p = pData; p != pEnd; ++p)
            p->~Entry_140C00160();
        if (!bFixed)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bFixed = 0;
    }
}
