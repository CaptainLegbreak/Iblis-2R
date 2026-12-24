// iblis: std:c++17
// Grows a vector of 0xC0-byte entries (a string, an int and a byte) to hold at least nCount: new capacity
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

struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0xA0];                         // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    ~String_14025D300()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Entry_1407D1A40
{
    String_14025D300 tName;              // 0x00
    int nValue;                                 // 0xB8
    unsigned char nKind;                        // 0xBC

    Entry_1407D1A40(Entry_1407D1A40&& other) : tName(std::move(other.tName)), nValue(other.nValue), nKind(other.nKind) {}
};

struct Vector_1407D1A40
{
    Entry_1407D1A40* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void Reserve(unsigned long long nCount);
};

// 0x00000001407D1A40
void Vector_1407D1A40::Reserve(unsigned long long nCount)
{
    if (nCount > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nCount)
            nNew = nCount;
        nCapacity = nNew;
        Entry_1407D1A40* pNew = (Entry_1407D1A40*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1407D1A40), 0x10);
        Entry_1407D1A40* pOut = pNew;
        Entry_1407D1A40* pEnd = pData + nSize;
        for (Entry_1407D1A40* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Entry_1407D1A40(std::move(*p));
        pEnd = pData + nSize;
        for (Entry_1407D1A40* p = pData; p != pEnd; ++p)
            p->~Entry_1407D1A40();
        if (!bFixed)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bFixed = 0;
    }
}
