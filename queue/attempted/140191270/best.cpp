// Creates an item unit of the given class for the client (previews, vendor stock) and returns it with the deleter that
// frees it. Returns an empty holder when there is no class.
#include "D2Assert.h"

#include <string.h>

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0

struct Payload_14071FDB0
{
    virtual void Destroy(int nFlags);
};
extern void* g_0000000141633B40[];   // 0x0000000141633B40

struct ItemData_140191270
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
struct Stats_140191270
{
    unsigned long long aUnk00[5];
};
struct Unit
{
    int type;                      // 0x00
    int classId;                   // 0x04
    unsigned char aUnk08[8];
    ItemData_140191270* data;      // 0x10
    unsigned char aUnk18[0x20];
    Stats_140191270* pDynamicPath; // 0x38
};

// Holds the deleter: bit 0 set: a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Deleter_140191270
{
    unsigned long long aStorage[5];

    Deleter_140191270() : aStorage() { aStorage[0] = 1; }
    explicit Deleter_140191270(void** pVtbl) { *(void***)aStorage = pVtbl; }
    Deleter_140191270(Deleter_140191270&& tOther) { sub_00000001400660D0(aStorage, tOther.aStorage); }
    ~Deleter_140191270()
    {
        Payload_14071FDB0* pPayload = Get();
        if (pPayload)
        {
            pPayload->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }

    Payload_14071FDB0* Get()
    {
        return (*(unsigned char*)aStorage & 1) ? (Payload_14071FDB0*)(aStorage[0] & ~1ull) : (Payload_14071FDB0*)this;
    }
};

struct UnitHolder_140191270
{
    Deleter_140191270 tDeleter;   // 0x00
    Unit* pUnit;                  // 0x28

    UnitHolder_140191270() : pUnit(nullptr) {}
    UnitHolder_140191270(Unit* pOwned, Deleter_140191270&& tHow) : tDeleter((Deleter_140191270&&)tHow), pUnit(pOwned) {}
    UnitHolder_140191270(UnitHolder_140191270&& tOther)
        : tDeleter((Deleter_140191270&&)tOther.tDeleter), pUnit(tOther.Release()) {}
    Unit* Release() { Unit* pOld = pUnit; pUnit = nullptr; return pOld; }
};

struct Settings_077F30
{
    unsigned char aUnk00[0x5C];
    bool n5C;               // 0x5C
};

struct Allocator_140191270
{
    virtual void Slot0();
    virtual void* Alloc(size_t nSize, size_t nAlignment);
};

extern unsigned char g_0000000141C78ABF;    // 0x0000000141C78ABF
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
extern Settings_077F30* g_0000000141D22448;      // 0x0000000141D22448
extern int g_PlayerIndex;              // 0x0000000141DD2314

Unit* sub_0000000140236D60(unsigned char nVersion, int nType);   // 0x0000000140236D60
// iblis: differs it returns the new unit and takes the version as a byte (movzx before the call)
void sub_0000000140226DC0(Unit* pUnit);     // 0x0000000140226DC0
// iblis: differs its own unit has its own view of the unit struct
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct Unit_140213940;               // the verified callers' name for Unit
void sub_000000014020DA40(Unit_140213940* pUnit, void* pUnused, int nCallback, int nArg);   // 0x000000014020DA40
void sub_00000001402E1970(unsigned char nVersion, Unit* pUnit, int nUnknown);   // 0x00000001402E1970
Unit* sub_000000014006B290(int nId);        // 0x000000014006B290
void sub_00000001402865D0(void* pOwner, Unit_140213940* pItem);   // 0x00000001402865D0

// 0x000000014022CF60
static __declspec(noinline) void sub_000000014022CF60(Unit* item, int fileIndex)
{
    D2_ASSERT(item);
    D2_ASSERT(item->type == 4);
    D2_ASSERT(item->data);
    item->data->fileIndex = fileIndex;
}

inline bool IsExpansion()
{
    if (g_0000000141D22448)
        return g_0000000141D22448->n5C == 1;
    return false;
}

inline void SetItemFlag(Unit* pItem, unsigned int dwFlag, bool bSet)
{
    ItemData_140191270* pData = nullptr;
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

// 0x0000000140191270
UnitHolder_140191270 sub_0000000140191270(int nQuality, int nClassId, int nFileIndex, bool bIdentified, int nItemLevel,
                                          bool bRequirements)
{
    if (nClassId == -1)
        return UnitHolder_140191270();

    const unsigned char nVersion = g_0000000141C78ABF;
    Unit* pItem = sub_0000000140236D60(nVersion, 4);
    UnitHolder_140191270 tItem(pItem, Deleter_140191270(g_0000000141633B40));
    sub_0000000140226DC0(pItem);
    if (!pItem->pDynamicPath)
    {
        sub_000000014075F1C0();
        Stats_140191270* pStats = (Stats_140191270*)((Allocator_140191270*)((char*)&allocator))->Alloc(sizeof(Stats_140191270), 16);
        memset(pStats, 0, sizeof(Stats_140191270));
        pItem->pDynamicPath = pStats;
    }
    sub_000000014020DA40((Unit_140213940*)pItem, nullptr, 0, 0);
    pItem->classId = nClassId;
    pItem->data->nQuality = nQuality;
    pItem->data->wFormat = IsExpansion() ? 2 : 101;
    sub_000000014022CF60(pItem, nFileIndex);
    SetItemFlag(pItem, 0x10, bIdentified);
    SetItemFlag(pItem, 0x80000000, true);
    SetItemLevel(pItem, nItemLevel);
    if (bRequirements)
    {
        sub_00000001402E1970(nVersion, pItem, 0);
        sub_00000001402865D0(sub_000000014006B290(g_PlayerIndex), (Unit_140213940*)pItem);
    }
    return tItem;
}
