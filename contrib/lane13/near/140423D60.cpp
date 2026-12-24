#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x4];
    int dwUnitId;                           // 0x08
    char unk0x0C[0xCC];
    D2GameStrc* pGame;                      // 0xD8
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    unsigned int dwFlags;                   // 0x1C
    int nState;                             // 0x20
    float flExpireFrame;                    // 0x24
};
struct D2SkillsTxt
{
    char unk0x00[0x80];
    unsigned int dwAuraLenCalc;             // 0x80
    char unk0x84[0x1C];
    short wAuraState;                       // 0xA0
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStateCount;                        // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

D2SkillsTxt* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
int sub_000000014028D240(unsigned char version, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
D2StatListStrc* sub_000000014020EC20(D2UnitStrc* pUnit, int nState);   // 0x000000014020EC20
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x000000014020D7D0
void sub_0000000140255AD0(D2StatListStrc* pList, void (*pfnRemove)(unsigned char, D2UnitStrc*, int, D2StatListStrc*));   // 0x0000000140255AD0
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x000000014020DFF0
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
void Gfx(D2UnitStrc* pUnit, int nState);   // 0x0000000140255720
void sub_00000001402EC000(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
void sub_000000014041B5C0(D2UnitStrc* pUnit, D2StatListStrc* pList, const D2SkillsTxt* pSkillsTxtRecord, int nSkillId, int nSkillLevel);   // 0x000000014041B5C0
void sub_00000001402487B0(D2UnitStrc* pUnit, bool bRefresh);   // 0x00000001402487B0
void sub_0000000140318D70(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x0000000140318D70
void SKILLS_RemoveStateAndRefreshPassives(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pList);   // 0x0000000140363150

inline bool DATATBLS_IsState(D2GameStrc* pGame, short nState)
{
    return nState >= 0 && nState < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStateCount;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
}

inline void STATLIST_SetExpireFrame(D2StatListStrc* pStatList, int nExpireFrame)
{
    if (nExpireFrame > 0)
        pStatList->dwFlags |= 2;
    pStatList->flExpireFrame = static_cast<float>(nExpireFrame);
}

inline D2StatListStrc* STATLIST_AllocStateList(D2UnitStrc* pUnit, int nExpireFrame, const D2SkillsTxt* pSkillsTxt)
{
    D2StatListStrc* pStatList = AllocState(2, nExpireFrame, UNITS_GetUnitType(pUnit), UNITS_GetUnitId(pUnit));
    if (!pStatList)
        return nullptr;
    pStatList->nState = pSkillsTxt->wAuraState;
    sub_0000000140255AD0(pStatList, SKILLS_RemoveStateAndRefreshPassives);
    return pStatList;
}

// Puts the skill's aura state on a unit for as long as the skill says, or renews it, and gives it the skill's stats.
// 0x0000000140423D60
int sub_0000000140423D60(D2GameStrc* pGame, D2UnitStrc* pTarget, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    if (!DATATBLS_IsState(pGame, pSkillsTxt->wAuraState))
        return 0;
    const int nLength = sub_000000014028D240(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->dwAuraLenCalc, nSkillId, nSkillLevel);
    int nExpireFrame = pGame->dwGameFrame;
    nExpireFrame += nLength;
    D2StatListStrc* pStatList = sub_000000014020EC20(pTarget, pSkillsTxt->wAuraState);
    if (!pStatList)
    {
        pStatList = STATLIST_AllocStateList(pUnit, nExpireFrame, pSkillsTxt);
        if (!pStatList)
            return 0;
        Merge(pTarget, pStatList, 1);
        sub_00000001402554A0(pTarget, pSkillsTxt->wAuraState, 1);
        Gfx(pTarget, pSkillsTxt->wAuraState);
    }
    STATLIST_SetExpireFrame(pStatList, nExpireFrame);
    sub_00000001402EC000(pGame, pTarget, 12, nExpireFrame, nullptr, 0, 0, 0);
    sub_000000014041B5C0(pUnit, pStatList, pSkillsTxt, nSkillId, nSkillLevel);
    sub_00000001402487B0(pTarget, true);
    if (pTarget && pTarget->dwUnitType == 0)
        sub_0000000140318D70(pTarget->pGame, pTarget);
    return 1;
}
