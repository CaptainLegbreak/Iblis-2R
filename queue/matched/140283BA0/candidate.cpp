#include "D2Assert.h"
template<class T> struct HoldS { T v; };
template<class T> __forceinline T Hold3(T v) { HoldS<T> s; s.v = v; const HoldS<T>& r = s; return r.v; }
struct StatList_140283BA0
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x20[0x48];
    StatList_140283BA0* pPrevious;          // 0x68
    char unk0x70[0x20];
    StatList_140283BA0* pLastList;          // 0x90
};
struct StatRecord;
struct StatList;
struct List;
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB00(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
void sub_000000014020E4E0(unsigned char version, List* list, int unused, int value, unsigned short layer, void* context);   // 0x000000014020E4E0

struct D2DataTablesStrc
{
    char unk0x0000[0x14D0];
    int skillShift;                       // 0x14D0
    int skillMask;                        // 0x14D4
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Unit;
struct ItemExtra_140283BA0
{
    char unk0x00[0x10];
    Unit* pNextItem;                        // 0x10
};
struct ItemData_140283BA0
{
    char unk0x00[0xA0];
    ItemExtra_140283BA0 tExtra;             // 0xA0
};
struct Unit
{
    int nType;                              // 0x00
    char unk0x04[0xC];
    ItemData_140283BA0* pItemData;          // 0x10
    char unk0x18[0x70];
    StatList_140283BA0* stats;          // 0x88
    char unk0x90[0x12D];
    unsigned char nVersion;                 // 0x1BD
};
struct Inventory_140283BA0
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0xC];
    Unit* pFirstItem;                       // 0x10
};
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970

static __forceinline StatList_140283BA0* FirstWithFlag(const Unit* pUnit)
{
    StatList_140283BA0* p = pUnit->stats;
    if (p && p->dwFlags < 0)
        for (p = p->pLastList; p; p = p->pPrevious)
            if (p->dwFlags & 0x40)
                return p;
    return nullptr;
}
static __forceinline StatList_140283BA0* NextWithFlag(StatList_140283BA0* p)
{
    if (p)
        for (p = p->pPrevious; p; p = p->pPrevious)
            if (p->dwFlags & 0x40)
                return p;
    return nullptr;
}
static __forceinline Unit* CheckItem(Unit* p) { return p->nType != 4 ? nullptr : p; }
static __forceinline ItemExtra_140283BA0* GetExtra(Unit* p) { return p->nType == 4 && p->pItemData ? &p->pItemData->tExtra : nullptr; }
static __forceinline int GetCharges(unsigned char nVersion, StatList_140283BA0* p, unsigned short nLayer)
{
    if (!p)
        return 0;
    StatRecord* const pRecord = sub_00000001400DD5D0(nVersion, 204);
    return pRecord ? sub_000000014020BB00((StatList*)p, (204 << 16) + nLayer, pRecord) : 0;
}

// Sets how many charges of a skill the unit, or the first item it carries that has the skill, still holds.
// 0x0000000140283BA0
int sub_0000000140283BA0(Unit* pUnit, int nSkill, int nLevel, int nCharges)
{
    if (!pUnit || pUnit->nType != 4)
        return 0;
    const unsigned char nVersion = pUnit->nVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    const D2DataTablesStrc* const pTables = g_aDataTables[nVersion].pDataTables;
    const int nLayer = (nSkill << pTables->skillShift) + (nLevel & pTables->skillMask);
    for (StatList_140283BA0* pList = Hold3(FirstWithFlag(pUnit)); pList; pList = NextWithFlag(pList))
    {
        const unsigned short nKey = (unsigned short)nLayer;
        int nValue = GetCharges(nVersion, pList, nKey);
        if (nValue)
        {
            nValue >>= 8;
            if (nValue < 1 || nValue > 255)
                return 0;
            int n = nCharges > 0 ? nCharges : 0;
            n = n < nValue ? n : nValue;
            // non-original: an empty loop, no code is left of it, so that the compiler keeps the order of the original here
            for (int nOnce = 1; nOnce < 2; ++nOnce) {}
            nValue <<= 8;
            nValue += (unsigned char)n;
            sub_000000014020E4E0(nVersion, (List*)pList, 0, nValue, nKey, pUnit);
            return 1;
        }
    }
    const Inventory_140283BA0* const pInventory = (const Inventory_140283BA0*)sub_0000000140236970(pUnit);
    if (pInventory && pInventory->dwSignature == 0x1020304)
    {
        for (Unit* pItem = pInventory->pFirstItem; pItem;)
        {
            if (sub_0000000140283BA0(CheckItem(pItem), nSkill, nLevel, nCharges))
                return 1;
            ItemExtra_140283BA0* const pExtra = GetExtra(pItem);
            if (!pExtra)
                break;
            pItem = pExtra->pNextItem;
        }
    }
    return 0;
}

