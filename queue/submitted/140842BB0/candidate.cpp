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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0xA0];                         // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    ~String_1402A5050()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Entry_140842BB0
{
    String_1402A5050 tName;              // 0x00
    int nValue;                                 // 0xB8
    unsigned char nKind;                        // 0xBC

    Entry_140842BB0(Entry_140842BB0&& other) : tName(std::move(other.tName)), nValue(other.nValue), nKind(other.nKind) {}
};

struct Vector_140842BB0
{
    Entry_140842BB0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void Reserve(unsigned long long nCount);
};

// 0x0000000140842BB0
void Vector_140842BB0::Reserve(unsigned long long nCount)
{
    if (nCount > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nCount)
            nNew = nCount;
        nCapacity = nNew;
        Entry_140842BB0* pNew = (Entry_140842BB0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140842BB0), 0x10);
        Entry_140842BB0* pOut = pNew;
        Entry_140842BB0* pEnd = pData + nSize;
        for (Entry_140842BB0* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Entry_140842BB0(std::move(*p));
        pEnd = pData + nSize;
        for (Entry_140842BB0* p = pData; p != pEnd; ++p)
            p->~Entry_140842BB0();
        if (!bFixed)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bFixed = 0;
    }
}
