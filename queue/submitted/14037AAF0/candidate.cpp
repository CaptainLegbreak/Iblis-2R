// Uses an item: one with charges must have some left, the item's use must be known, it has to need a target exactly when
// one is given, and the item's own condition must hold. The use's handler then does the rest.
#include "D2Assert.h"

struct StatList;
struct StatRecord;
struct Object_1401B5340;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    char unk0x08[0x88 - 0x08];
    StatList* stats;                    // 0x88
    char unk0x90[0xB2 - 0x90];
    unsigned short nSoundId;                  // 0xB2
    char unk0xB4[4];
    D2UnitStrc* pSoundSync;               // 0xB8
    char unk0xC0[0x124 - 0xC0];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[0x1BD - 0x128];
    unsigned char nVersion;                 // 0x1BD
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
};

struct Record_140214DE0
{
    char unk0x00[0x108];
    int nUseCondition;                      // 0x108
    char unk0x10C[0x144 - 0x10C];
    unsigned char nTargetCursor;            // 0x144
};

struct Group_1401FC170
{
    int nUse;                               // 0x00
};

StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int GetTotal(StatList*, int, StatRecord*);   // 0x000000014020BB70
Group_1401FC170* sub_00000001401FC170(unsigned char nVersion, D2UnitStrc* pItem);   // 0x00000001401FC170
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
int ITEMSIsA(void* pItem, int nItemType);   // 0x000000014022CD00
int sub_000000014028D990(unsigned char nVersion, Object_1401B5340* pUnit, void* pItem, unsigned int nCalc);   // 0x000000014028D990
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

typedef bool (*ItemUse_14037AAF0)(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);
extern ItemUse_14037AAF0 const g_00000001415731A0[11];   // 0x00000001415731A0

inline int STATLIST_GetUnitStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* const pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* const pRecord = sub_00000001400DD5D0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, (nStat << 16) | nLayer, pRecord);
}

inline int UNIT_GetClassId(const D2UnitStrc* pUnit)
{
    int nClassId = -1;
    if (pUnit)
        nClassId = pUnit->dwClassId;
    return nClassId;
}

inline void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget)
{
    D2_ASSERT(pUnit);
    pUnit->nSoundId = nSoundId;
    pUnit->pSoundSync = pTarget;
    sub_0000000140262540(pUnit);
    pUnit->dwFlags |= 0x400;
}

// 0x000000014037AAF0
bool sub_000000014037AAF0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem, D2UnitStrc* pTarget)
{
    if (ITEMSIsA(pItem, 0x12) && STATLIST_GetUnitStat(pItem, 70, 0) <= 0)
        return false;

    const Group_1401FC170* const pUse = sub_00000001401FC170(pGame->nVersion, pItem);
    if (!pUse)
        return false;
    if (pUse->nUse < 0 || (unsigned long long)pUse->nUse >= 11)
        return false;

    const bool bTargeted = sub_0000000140214DE0(pGame->nVersion, UNIT_GetClassId(pItem))->nTargetCursor != 0xFF;
    const bool bHasTarget = pTarget != nullptr;
    if (bTargeted != bHasTarget)
        return false;

    const Record_140214DE0* const pRecord = sub_0000000140214DE0(pGame->nVersion, UNIT_GetClassId(pItem));
    if (pRecord && pRecord->nUseCondition != -1 && !sub_000000014028D990(pGame->nVersion, reinterpret_cast<Object_1401B5340*>(pPlayer), pItem, pRecord->nUseCondition))
    {
        SUNIT_AttachSound(pPlayer, 20, nullptr);
        return false;
    }
    const ItemUse_14037AAF0 pfnUse = g_00000001415731A0[pUse->nUse];
    return pfnUse(pGame, pPlayer, bTargeted ? pTarget : pItem);
}
