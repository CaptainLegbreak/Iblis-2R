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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_000000014005D040(const String_000000014005D040& other) { sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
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

struct Block_1406096B0
{
    unsigned int anData[0x101];
};

struct Optional_1406096B0;
Optional_1406096B0* sub_00000001406096B0(Optional_1406096B0* pThis, const Optional_1406096B0* pOther);   // 0x00000001406096B0

struct Optional_1406096B0
{
    union { Block_1406096B0 tValue; };      // 0x000
    bool bHasValue;                         // 0x404

    Optional_1406096B0(const Optional_1406096B0& tOther) { sub_00000001406096B0(this, &tOther); }
    Optional_1406096B0(Optional_1406096B0&& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            new (&tValue) Block_1406096B0(static_cast<Block_1406096B0&&>(tOther.tValue));
    }
    ~Optional_1406096B0() { bHasValue = false; }
};

struct Entry_140609390
{
    int n00;                                // 0x000
    int n04;                                // 0x004
    String_000000014005D040 tText;          // 0x008
    Optional_1406096B0 tBlock;              // 0x030

    Entry_140609390(const Entry_140609390&) = default;
    Entry_140609390(Entry_140609390&&) = default;
};

struct Vector_140609390
{
    Entry_140609390* pData;                 // 0x00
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
            Entry_140609390* pNew = (Entry_140609390*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140609390), 0x10);
            Entry_140609390* pOut = pNew;
            Entry_140609390* pEnd = pData + nSize;
            for (Entry_140609390* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140609390(static_cast<Entry_140609390&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140609390* p = pData; p != pEnd; ++p)
                p->~Entry_140609390();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_140609390& tValue);
};

// Appends a copy of an entry, which may be one of the vector's own.
// 0x0000000140609390
void Vector_140609390::PushBack(const Entry_140609390& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    if (nIndex < nSize)
        new (pData + nSize) Entry_140609390(pData[nIndex]);
    else
        new (pData + nSize) Entry_140609390(tValue);
    ++nSize;
}
