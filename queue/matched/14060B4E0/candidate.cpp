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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_000000014005D040(String_000000014005D040&& tOther);   // 0x000000014005D040
};

struct Quad_14060B4E0
{
    int aValues[4];                         // 0x00
};

struct Pair_14060B4E0
{
    int aValues[2];                         // 0x00
};

struct Block_14060B4E0
{
    unsigned long long aData[75];           // 0x000
};

struct Entry_14060B4E0
{
    String_000000014005D040 tFirst;         // 0x000
    String_000000014005D040 tSecond;        // 0x028
    Quad_14060B4E0 t050;                    // 0x050
    Quad_14060B4E0 t060;                    // 0x060
    Quad_14060B4E0 t070;                    // 0x070
    Block_14060B4E0 tBlock;                 // 0x080
    unsigned char bFlag2D8;                 // 0x2D8
    unsigned char bFlag2D9;                 // 0x2D9
    Pair_14060B4E0 t2DC;                    // 0x2DC

    Entry_14060B4E0(Entry_14060B4E0&& t) = default;
};

struct Entry_14060B8F0;
void sub_000000014060B8F0(Entry_14060B8F0* pFirst, Entry_14060B8F0* pLast);   // 0x000000014060B8F0

struct Array_14060B4E0
{
    Entry_14060B4E0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static void Destroy(Entry_14060B4E0* pFirst, Entry_14060B4E0* pLast)
    {
        sub_000000014060B8F0(reinterpret_cast<Entry_14060B8F0*>(pFirst), reinterpret_cast<Entry_14060B8F0*>(pLast));
    }

    void Reserve(unsigned long long nNeeded);
};

// 0x000000014060B4E0
void Array_14060B4E0::Reserve(unsigned long long nNeeded)
{
    if (nNeeded > nCapacity)
    {
        unsigned long long nNew = (nCapacity >> 1) + nCapacity;
        if (nNew < nNeeded)
            nNew = nNeeded;
        nCapacity = nNew;
        Entry_14060B4E0* pNew = static_cast<Entry_14060B4E0*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_14060B4E0), 16));
        Entry_14060B4E0* pTo = pNew;
        for (Entry_14060B4E0 *pFrom = pData, *pEnd = pFrom + nSize; pFrom != pEnd; ++pFrom, ++pTo)
            new (pTo) Entry_14060B4E0(static_cast<Entry_14060B4E0&&>(*pFrom));
        Destroy(pData, pData + nSize);
        if (!bNotOwned)
        {
            Entry_14060B4E0* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        bNotOwned = 0;
        pData = pNew;
    }
}
