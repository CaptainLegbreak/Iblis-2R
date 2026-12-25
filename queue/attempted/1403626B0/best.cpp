#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2ClientStrc;
struct D2UnitStrc;
struct D2StatListStrc;
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    char unk0x0C[4];
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char unk0x18[0x140];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x5D];
    unsigned char nVersion;                 // 0x1BD
};
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x0107[0x2230 - 0x107];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];
    D2UnitStrc* pObjectList[128];
    D2UnitStrc* pItemList[128];
    D2UnitStrc* pMissileList[128];
};
struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    char unk0x08[0x38];
    int nSkillLevel;                        // 0x40
};
struct D2DataTablesStrc
{
    char unk0x0000[0x14D0];
    int skillShift;                         // 0x14D0
    int skillMask;                          // 0x14D4
    char unk0x14D8[8];
    void* pLimit_1500;                      // 0x14E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct StatRecord;
struct StatList;
struct List;
int sub_0000000140283980(D2UnitStrc* pItem, int nSkillId, int nSkillLevel, int* pCharges, D2StatListStrc** ppStatList);   // 0x0000000140283980
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB00(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
void sub_000000014020E4E0(unsigned char version, List* list, int unused, int value, unsigned short layer, void* context);   // 0x000000014020E4E0
void sub_00000001403122E0(D2ClientStrc* pClient, D2UnitStrc* pItem, unsigned int nOwnerId, int nStat, int nValue, unsigned short nLayer);   // 0x00000001403122E0

static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);
// 0x000000014032BC10
static D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnit = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppUnit)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppUnit; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->dwUnitId == nUnitId)
            return pUnit;
    }
    return nullptr;
}
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int SKILLS_GetSkillId(D2SkillStrc* pSkill)
{
    return !pSkill ? 0 : pSkill->pSkillsTxt->nSkillId;
}
__forceinline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill)
{
    if (!pUnit || !pSkill)
        return 0;
    const int nLevel = pSkill->nSkillLevel;
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nVersion));
}
__forceinline int GetCharges(unsigned char nVersion, D2StatListStrc* pStatList, unsigned short nLayer)
{
    if (!pStatList)
        return 0;
    StatRecord* const pRecord = sub_00000001400DD5D0(nVersion, 204);
    return pRecord ? sub_000000014020BB00((StatList*)pStatList, (204 << 16) + nLayer, pRecord) : 0;
}
inline D2ClientStrc* GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

// Uses up one charge of a charged item's skill and tells the player's client the new count.
// 0x00000001403626B0
int sub_00000001403626B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nItemId)
{
    D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, nItemId);
    if (!pItem)
        return 0;
    const int nSkillId = SKILLS_GetSkillId(pSkill);
    const int nLevel = SKILLS_GetSkillLevel(pUnit, pSkill);
    int nCharges = 0;
    D2StatListStrc* pStatList = nullptr;
    if (!sub_0000000140283980(pItem, nSkillId, nLevel, &nCharges, &pStatList) || nCharges <= 0)
        return 0;
    const D2DataTablesStrc* const pTables = DATATBLS_GetDataTables(pGame->nVersion);
    const int nLayer = (nSkillId << pTables->skillShift) + (nLevel & pTables->skillMask);
    const unsigned short nKey = (unsigned short)nLayer;
    int nValue = GetCharges(pGame->nVersion, pStatList, nKey);
    if (!nValue)
        return 0;
    nValue >>= 8;
    --nCharges;
    if (nValue < 1 || nValue > 255)
        return 0;
    int n = nCharges > 0 ? nCharges : 0;
    n = n < nValue ? n : nValue;
    nValue <<= 8;
    nValue += (unsigned char)n;
    // the third argument is one that the callee never reads; its value is not known
    sub_000000014020E4E0(pGame->nVersion, (List*)pStatList, 0, nValue, nKey, pItem);
    sub_00000001403122E0(GetClient(pUnit), pItem, 0, 204, nValue, nKey);
    return 1;
}
