// iblis: std:c++17
#include <algorithm>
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

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_000000014005D060
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_000000014005D060(const String_000000014005D060& other) { sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
    ~String_000000014005D060()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Block_140679030
{
    unsigned int anData[0x101];
};

struct Optional_140679030;
Optional_140679030* sub_0000000140679030(Optional_140679030* pThis, const Optional_140679030* pOther);   // 0x0000000140679030

struct Optional_140679030
{
    union { Block_140679030 tValue; };      // 0x000
    bool bHasValue;                         // 0x404

    Optional_140679030(const Optional_140679030& tOther) { sub_0000000140679030(this, &tOther); }
    Optional_140679030(Optional_140679030&& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            new (&tValue) Block_140679030(static_cast<Block_140679030&&>(tOther.tValue));
    }
    ~Optional_140679030() { bHasValue = false; }
};

struct Entry_140678D10
{
    int n00;                                // 0x000
    int n04;                                // 0x004
    String_000000014005D060 tText;          // 0x008
    Optional_140679030 tBlock;              // 0x030

    Entry_140678D10(const Entry_140678D10&) = default;
    Entry_140678D10(Entry_140678D10&&) = default;
};

struct Vector_140678D10
{
    Entry_140678D10* pData;                 // 0x00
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
            Entry_140678D10* pNew = (Entry_140678D10*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140678D10), 0x10);
            Entry_140678D10* pOut = pNew;
            Entry_140678D10* pEnd = pData + nSize;
            for (Entry_140678D10* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140678D10(static_cast<Entry_140678D10&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140678D10* p = pData; p != pEnd; ++p)
                p->~Entry_140678D10();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_140678D10& tValue);
};

// Appends a copy of an entry, which may be one of the vector's own.
// 0x0000000140678D10
void Vector_140678D10::PushBack(const Entry_140678D10& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    if (nIndex < nSize)
        new (pData + nSize) Entry_140678D10(pData[nIndex]);
    else
        new (pData + nSize) Entry_140678D10(tValue);
    ++nSize;
}
