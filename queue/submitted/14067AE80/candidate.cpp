// iblis: std:c++17
// Grows an array of 0x2E8-byte entries (two strings and plain data): by half again, at least to the size asked for.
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

struct String_000000014005D060
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_000000014005D060(String_000000014005D060&& tOther);   // 0x000000014005D060
};

struct Quad_14067AE80
{
    int aValues[4];                         // 0x00
};

struct Pair_14067AE80
{
    int aValues[2];                         // 0x00
};

struct Block_14067AE80
{
    unsigned long long aData[75];           // 0x000
};

struct Entry_14067AE80
{
    String_000000014005D060 tFirst;         // 0x000
    String_000000014005D060 tSecond;        // 0x028
    Quad_14067AE80 t050;                    // 0x050
    Quad_14067AE80 t060;                    // 0x060
    Quad_14067AE80 t070;                    // 0x070
    Block_14067AE80 tBlock;                 // 0x080
    unsigned char bFlag2D8;                 // 0x2D8
    unsigned char bFlag2D9;                 // 0x2D9
    Pair_14067AE80 t2DC;                    // 0x2DC

    Entry_14067AE80(Entry_14067AE80&& t) = default;
};

struct Entry_14067B290;
void sub_000000014067B290(Entry_14067B290* pFirst, Entry_14067B290* pLast);   // 0x000000014067B290

struct Array_14067AE80
{
    Entry_14067AE80* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static void Destroy(Entry_14067AE80* pFirst, Entry_14067AE80* pLast)
    {
        sub_000000014067B290(reinterpret_cast<Entry_14067B290*>(pFirst), reinterpret_cast<Entry_14067B290*>(pLast));
    }

    void Reserve(unsigned long long nNeeded);
};

// 0x000000014067AE80
void Array_14067AE80::Reserve(unsigned long long nNeeded)
{
    if (nNeeded > nCapacity)
    {
        unsigned long long nNew = (nCapacity >> 1) + nCapacity;
        if (nNew < nNeeded)
            nNew = nNeeded;
        nCapacity = nNew;
        Entry_14067AE80* pNew = static_cast<Entry_14067AE80*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_14067AE80), 16));
        Entry_14067AE80* pTo = pNew;
        for (Entry_14067AE80 *pFrom = pData, *pEnd = pFrom + nSize; pFrom != pEnd; ++pFrom, ++pTo)
            new (pTo) Entry_14067AE80(static_cast<Entry_14067AE80&&>(*pFrom));
        Destroy(pData, pData + nSize);
        if (!bNotOwned)
        {
            Entry_14067AE80* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        bNotOwned = 0;
        pData = pNew;
    }
}
