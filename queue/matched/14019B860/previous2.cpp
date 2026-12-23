// iblis: std:c++17
// sets up the tab table of the terror/level list: allocates the type flags and adds one tab per record of the table
#include "D2Assert.h"
#include <new>
#include <string.h>

typedef unsigned char uint8_t;
struct IMemory_4019B860
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_4019B860
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_4019B860* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_4019B860* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
extern char allocator[];   // 0x0000000141D0B100

struct Ids_4019B860
{
    int an[9];
};
struct Item_4019B860
{
    bool bReady = false;                    // 0x00
    Ids_4019B860 tIds;                             // 0x04
    uint8_t aTypes[9];                      // 0x28

    __forceinline Item_4019B860(const Ids_4019B860& t) : tIds(t) { memset(aTypes, 0xFF, sizeof(aTypes)); }
};

struct Vector_4019B860
{
    Item_4019B860* pData;                          // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_4019B860* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_4019B860*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_4019B860**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_4019B860* p, Item_4019B860* pEnd, Item_4019B860* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_4019B860* const pNew = static_cast<Item_4019B860*>(Allocate(nNew * sizeof(Item_4019B860), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Item_4019B860& t)
    {
        const unsigned long long nIndex = &t - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Item_4019B860* const pTo = pData + nSize;
        if (nIndex < nSize)
            *pTo = pData[nIndex];
        else
            *pTo = t;
        ++nSize;
    }
};
static Vector_4019B860 g_0000000141E149A0;   // 0x0000000141E149A0
// iblis: differs the same global, seen through the types this unit names

struct Record_4019B860
{
    char a00[0x68];                         // 0x00
    Ids_4019B860 tIds;                             // 0x68
};
struct Records_4019B860
{
    Record_4019B860* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline const Record_4019B860* begin() const { return pData; }
    __forceinline const Record_4019B860* end() const { return pData + nSize; }
};
struct D2DataTablesStrc
{
    char a00[0x100];                        // 0x00
    Records_4019B860 tRecords_100;                    // 0x100
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0
struct TypeMask_4019B860
{
    unsigned short nWord;
    unsigned short nMask;
};
extern const TypeMask_4019B860 g_00000001419EFFE0[0x70];   // 0x00000001419EFFE0
// iblis: differs the same global, seen through the types this unit names
static unsigned short* g_0000000141D705E0;   // 0x0000000141D705E0

static __forceinline D2DataTablesStrc* GetTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
struct BitBuffer_4019B860 { unsigned short* pWords; __forceinline void Set(int nBit) { pWords[g_00000001419EFFE0[nBit].nWord] |= g_00000001419EFFE0[nBit].nMask; } };
static __forceinline void* AllocateFlags()
{
    sub_00000001407D0100();
    return reinterpret_cast<IMemory_4019B860*>(allocator)->Allocate(16, 16);
}

// 0x000000014019B860
void sub_000000014019B860()
{
    const uint8_t nVersion = (*(uint8_t*)&g_0000000141D67CD0);
    BitBuffer_4019B860 tFlags;
    tFlags.pWords = static_cast<unsigned short*>(AllocateFlags());
    memset(tFlags.pWords, 0, 16);
    tFlags.pWords[0] = 0x102;
    tFlags.Set(0);
    g_0000000141D705E0 = tFlags.pWords;
    const Records_4019B860* pRecords = &GetTables(nVersion)->tRecords_100;
    for (const Record_4019B860 *p = pRecords->pData, *pEnd = p + pRecords->nSize; p != pEnd; ++p)
    {
        Record_4019B860 aAll[1] = {*p};
        const Record_4019B860& t = aAll[0];
        g_0000000141E149A0.PushBack(Item_4019B860(t.tIds));
    }
}
