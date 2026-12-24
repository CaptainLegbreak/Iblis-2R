// starts the list of running entries again: every entry whose name begins with the text and that has not ended yet
#include <new>
// non-original: a loop that vanishes; it only changes how often the optimizer goes round, which decides the order of operands
static __forceinline int VanishingLoop(int n)
{
    int nSum = 0;
    for (int i = 0; i < n; ++i)
        nSum += i;
    return nSum;
}
struct RoomWord { unsigned long long nCapacity : 63; unsigned long long bNotOwned : 1; };
#include <string.h>
struct IMemory_140BFE450
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140BFE450
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140BFE450* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140BFE450* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names
struct FileTime_140BFE450
{
    unsigned int nLow;                      // 0x00
    unsigned int nHigh;                     // 0x04
};
typedef void (*D2GetSystemTimeFn)(FileTime_140BFE450* pTime);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868
// iblis: differs the same global, seen through the types this unit names
unsigned long long sub_000000014005F000(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize);   // 0x000000014005F000
void sub_0000000140B8A610();   // 0x0000000140B8A610

struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nBits;                        // 0x10
    char aRoom[0x10];                       // 0x18

    void sub_000000014005CDB0(const char* pFrom, unsigned long long nCount);   // 0x000000014005CDB0
    // iblis: differs a constructor there, called here by its address
    __forceinline String_000000014005D040(const String_000000014005D040& t) { sub_000000014005CDB0(t.pData, t.nSize); }
    String_000000014005D040(String_000000014005D040&& t);   // 0x000000014005D040
    __forceinline ~String_000000014005D040()
    {
        if (nBits >= 0)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Item_140BFE450
{
    unsigned long long nEnd;                // 0x00
    String_000000014005D040 tName;                   // 0x08

    __forceinline Item_140BFE450(unsigned long long n, const String_000000014005D040& t) : nEnd(n), tName(t) {}
    __forceinline Item_140BFE450(Item_140BFE450&& t) : nEnd(t.nEnd), tName(static_cast<String_000000014005D040&&>(t.tName)) {}
};
struct Vector_140BFE450
{
    Item_140BFE450* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140BFE450* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140BFE450*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140BFE450**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140BFE450* p, Item_140BFE450* pEnd, Item_140BFE450* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140BFE450(static_cast<Item_140BFE450&&>(*p));
    }
    static __forceinline void DestroyRange(Item_140BFE450* p, Item_140BFE450* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140BFE450();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (VanishingLoop(1)) *reinterpret_cast<volatile char*>(3) = 0;
        if (nWanted > nCapacity)
        {
            const unsigned long long nMore = nCapacity + nCapacity / 2;
            const RoomWord tRoom = reinterpret_cast<const RoomWord*>(this)[2];
            const unsigned long long nNew = tRoom.nCapacity + tRoom.nCapacity / 2 < nWanted ? nWanted : tRoom.nCapacity + tRoom.nCapacity / 2;
            nCapacity = nNew;
            Item_140BFE450* const pNew = static_cast<Item_140BFE450*>(Allocate(nNew * sizeof(Item_140BFE450), 16));
            MoveRange(pData, pData + nSize, pNew);
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void Add(const unsigned long long& n, const String_000000014005D040& t)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (pData + nSize) Item_140BFE450(n, t);
        ++nSize;
    }
};
static Vector_140BFE450 g_0000000141FCE4C8;   // 0x0000000141FCE4C8
// iblis: differs the same global, seen through the types this unit names
struct Known_140BFE450
{
    String_000000014005D040 tName;                   // 0x00
    unsigned long long nEnd;                // 0x28
};
struct KnownList_140BFE450
{
    Known_140BFE450* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nBits;                        // 0x10

    __forceinline Known_140BFE450* begin() { return pData; }
    __forceinline Known_140BFE450* end() { return pData + nSize; }
};
struct Owner_140BFE450
{
    char a00[0xD0];                         // 0x00
    KnownList_140BFE450 tKnown;             // 0xD0

    void Restart(const char* pName, FileTime_140BFE450 tTime);
};
static __forceinline unsigned long long Length(const char* p) { return *p ? strlen(p) : 0; }
static __forceinline long long Now(FileTime_140BFE450& tTime)
{
    g_0000000141C2D868(&tTime);
    union { struct { unsigned int nLow, nHigh; }; long long n; } t;
    t.nHigh = tTime.nHigh;
    t.nLow = tTime.nLow;
    return (t.n * 100 + 0x5E6684F4B3960000) / 1000000000;
}

// 0x0000000140BFE450
void Owner_140BFE450::Restart(const char* pName, FileTime_140BFE450 tTime)
{
    const unsigned long long nNow = Now(tTime);
    sub_0000000140B8A610();
    for (Known_140BFE450& t : tKnown)
        if (sub_000000014005F000(t.tName.pData, t.tName.nSize, pName, 0, Length(pName)) == 0 && t.nEnd > nNow)
            g_0000000141FCE4C8.Add(t.nEnd, t.tName);
}
