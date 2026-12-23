// Creates an item unit of the given class for the client (previews, vendor stock) and returns it with the deleter that
// frees it. Returns an empty holder when there is no class.
#include "D2Assert.h"

#include <string.h>

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

struct Payload_14071FDB0
{
    virtual void Destroy(int nFlags);
};
extern void* g_000000014171FDB0[];   // 0x000000014171FDB0

struct ItemData_1401D3670
{
    int nQuality;                  // 0x00
    unsigned char aUnk04[0x14];
    unsigned int dwFlags;          // 0x18
    unsigned char aUnk1C[0x18];
    int fileIndex;                 // 0x34
    int nItemLevel;                // 0x38
    unsigned char aUnk3C[4];
    unsigned short wFormat;        // 0x40
};
struct Stats_1401D3670
{
    unsigned long long aUnk00[5];
};
struct Unit
{
    int type;                      // 0x00
    int classId;                   // 0x04
    unsigned char aUnk08[8];
    ItemData_1401D3670* data;      // 0x10
    unsigned char aUnk18[0x20];
    Stats_1401D3670* pDynamicPath; // 0x38
};

// Holds the deleter: bit 0 set: a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Deleter_1401D3670
{
    unsigned long long aStorage[5];

    Deleter_1401D3670() : aStorage() { aStorage[0] = 1; }
    explicit Deleter_1401D3670(void** pVtbl) { *(void***)aStorage = pVtbl; }
    Deleter_1401D3670(Deleter_1401D3670&& tOther) { sub_000000014006B8F0(aStorage, tOther.aStorage); }
    ~Deleter_1401D3670()
    {
        Payload_14071FDB0* pPayload = Get();
        if (pPayload)
        {
            pPayload->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }

    Payload_14071FDB0* Get()
    {
        return (*(unsigned char*)aStorage & 1) ? (Payload_14071FDB0*)(aStorage[0] & ~1ull) : (Payload_14071FDB0*)this;
    }
};

struct UnitHolder_1401D3670
{
    Deleter_1401D3670 tDeleter;   // 0x00
    Unit* pUnit;                  // 0x28

    UnitHolder_1401D3670() : pUnit(nullptr) {}
    UnitHolder_1401D3670(Unit* pOwned, Deleter_1401D3670&& tHow) : tDeleter((Deleter_1401D3670&&)tHow), pUnit(pOwned) {}
    UnitHolder_1401D3670(UnitHolder_1401D3670&& tOther)
        : tDeleter((Deleter_1401D3670&&)tOther.tDeleter), pUnit(tOther.Release()) {}
    Unit* Release() { Unit* pOld = pUnit; pUnit = nullptr; return pOld; }
};

struct Settings_077F30
{
    unsigned char aUnk00[0x5C];
    bool n5C;               // 0x5C
};

struct Allocator_1401D3670
{
    virtual void Slot0();
    virtual void* Alloc(size_t nSize, size_t nAlignment);
};

extern unsigned char g_0000000141D67CD0;    // 0x0000000141D67CD0
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
extern Settings_077F30* g_0000000141E11688;      // 0x0000000141E11688
extern int g_PlayerIndex;              // 0x0000000141EBE5EC

Unit* sub_000000014027DC70(unsigned char nVersion, int nType);   // 0x000000014027DC70
// iblis: differs it returns the new unit and takes the version as a byte (movzx before the call)
void sub_000000014026DD00(Unit* pUnit);     // 0x000000014026DD00
// iblis: differs its own unit has its own view of the unit struct
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct Unit_140213940;               // the verified callers' name for Unit
void sub_00000001402537A0(Unit_140213940* pUnit, void* pUnused, int nCallback, int nArg);   // 0x00000001402537A0
void sub_000000014032ADE0(unsigned char nVersion, Unit* pUnit, int nUnknown);   // 0x000000014032ADE0
Unit* sub_0000000140073B10(int nId);        // 0x0000000140073B10
void sub_00000001402CFDF0(void* pOwner, Unit_140213940* pItem);   // 0x00000001402CFDF0

// 0x0000000140273BC0
static __declspec(noinline) void sub_0000000140273BC0(Unit* item, int fileIndex)
{
    D2_ASSERT(item);
    D2_ASSERT(item->type == 4);
    D2_ASSERT(item->data);
    item->data->fileIndex = fileIndex;
}

inline bool IsExpansion()
{
    if (g_0000000141E11688)
        return g_0000000141E11688->n5C == 1;
    return false;
}

inline void SetItemFlag(Unit* pItem, unsigned int dwFlag, bool bSet)
{
    ItemData_1401D3670* pData = nullptr;
    if (pItem && pItem->type == 4)
        pData = pItem->data;
    if (pData)
    {
        if (bSet)
            pData->dwFlags |= dwFlag;
        else
            pData->dwFlags &= ~dwFlag;
    }
}

inline void SetItemLevel(Unit* pItem, int nLevel)
{
    if (pItem && pItem->type == 4 && pItem->data)
        pItem->data->nItemLevel = nLevel >= 1 ? nLevel : 1;
}

// 0x00000001401D3670
UnitHolder_1401D3670 sub_00000001401D3670(int nQuality, int nClassId, int nFileIndex, bool bIdentified, int nItemLevel,
                                          bool bRequirements)
{
    if (nClassId == -1)
        return UnitHolder_1401D3670();

    const unsigned char nVersion = g_0000000141D67CD0;
    Unit* pItem = sub_000000014027DC70(nVersion, 4);
    UnitHolder_1401D3670 tItem(pItem, Deleter_1401D3670(g_000000014171FDB0));
    sub_000000014026DD00(pItem);
    if (!pItem->pDynamicPath)
    {
        sub_00000001407D0100();
        Stats_1401D3670* pStats = (Stats_1401D3670*)((Allocator_1401D3670*)((char*)&allocator))->Alloc(sizeof(Stats_1401D3670), 16);
        memset(pStats, 0, sizeof(Stats_1401D3670));
        pItem->pDynamicPath = pStats;
    }
    sub_00000001402537A0((Unit_140213940*)pItem, nullptr, 0, 0);
    pItem->classId = nClassId;
    pItem->data->nQuality = nQuality;
    pItem->data->wFormat = IsExpansion() ? 2 : 101;
    sub_0000000140273BC0(pItem, nFileIndex);
    SetItemFlag(pItem, 0x10, bIdentified);
    SetItemFlag(pItem, 0x80000000, true);
    SetItemLevel(pItem, nItemLevel);
    if (bRequirements)
    {
        sub_000000014032ADE0(nVersion, pItem, 0);
        sub_00000001402CFDF0(sub_0000000140073B10(g_PlayerIndex), (Unit_140213940*)pItem);
    }
    return tItem;
}
