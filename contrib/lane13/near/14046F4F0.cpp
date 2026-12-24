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
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

D2SkillsTxt* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
int sub_00000001402C1610(unsigned char version, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
D2StatListStrc* sub_0000000140254A60(D2UnitStrc* pUnit, int nState);   // 0x0000000140254A60
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
void sub_0000000140255AD0(D2StatListStrc* pList, void (*pfnRemove)(unsigned char, D2UnitStrc*, int, D2StatListStrc*));   // 0x0000000140255AD0
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
void Gfx(D2UnitStrc* pUnit, int nState);   // 0x000000014029D440
void sub_0000000140336310(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
void sub_0000000140466D20(D2UnitStrc* pUnit, D2StatListStrc* pList, const D2SkillsTxt* pSkillsTxtRecord, int nSkillId, int nSkillLevel);   // 0x0000000140466D20
void sub_000000014028F7C0(D2UnitStrc* pUnit, bool bRefresh);   // 0x000000014028F7C0
void sub_00000001403640F0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001403640F0
void SKILLS_RemoveStateAndRefreshPassives(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pList);   // 0x00000001403AEE60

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
// 0x000000014046F4F0
int sub_000000014046F4F0(D2GameStrc* pGame, D2UnitStrc* pTarget, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    if (!DATATBLS_IsState(pGame, pSkillsTxt->wAuraState))
        return 0;
    const int nLength = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->dwAuraLenCalc, nSkillId, nSkillLevel);
    int nExpireFrame = pGame->dwGameFrame;
    nExpireFrame += nLength;
    D2StatListStrc* pStatList = sub_0000000140254A60(pTarget, pSkillsTxt->wAuraState);
    if (!pStatList)
    {
        pStatList = STATLIST_AllocStateList(pUnit, nExpireFrame, pSkillsTxt);
        if (!pStatList)
            return 0;
        Merge(pTarget, pStatList, 1);
        sub_000000014029D1C0(pTarget, pSkillsTxt->wAuraState, 1);
        Gfx(pTarget, pSkillsTxt->wAuraState);
    }
    STATLIST_SetExpireFrame(pStatList, nExpireFrame);
    sub_0000000140336310(pGame, pTarget, 12, nExpireFrame, nullptr, 0, 0, 0);
    sub_0000000140466D20(pUnit, pStatList, pSkillsTxt, nSkillId, nSkillLevel);
    sub_000000014028F7C0(pTarget, true);
    if (pTarget && pTarget->dwUnitType == 0)
        sub_00000001403640F0(pTarget->pGame, pTarget);
    return 1;
}
