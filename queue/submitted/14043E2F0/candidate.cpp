// Decides whether a monster's thinking may use a skill now, by the skill's kind of AI use: some only in combat, some only
// outside it, some only with a target, and none while the state that the skill gives is still there.
#include "D2Assert.h"

struct Object_140EF5AA0;
struct D2GameStrc
{
    char aUnk000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2UnitStrc;
struct D2AiTickStrc
{
    char aUnk00[0x10];
    D2UnitStrc* pTarget;                    // 0x10
    char aUnk18[0xC];
    int bCombat;                            // 0x24
};
struct Record_1401B7560
{
    char aUnk000[0x24];
    unsigned char aFlags[0x50];             // 0x24
    short aAuraStat[0x16];                  // 0x74
    short nState;                           // 0xA0
    short nAuraState;                       // 0xA2
    char aUnk0A4[0x234];
    unsigned char nAiType;                  // 0x2D8
};
struct StatList;
struct StatRecord;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
int sub_000000014043E200(Object_140EF5AA0* pGame, void* pOwner, void* pUnit, int nSkill);   // 0x000000014043E200
unsigned int sub_0000000140255660(D2UnitStrc* pUnit, int nState);   // 0x0000000140255660
struct Unit_14020EC20;
struct Entry_14020EC20;
Entry_14020EC20* sub_000000014020EC20(Unit_14020EC20* pUnit, int nState);   // 0x000000014020EC20
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB00(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00

static __forceinline int STATLIST_GetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, unsigned short nLayer)
{
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB00(pStatList, (nStat << 16) + (nLayer & 0xFFFF), pRecord);
}

// 0x000000014043E2F0
int sub_000000014043E2F0(D2GameStrc* pGame, void* pOwner, D2UnitStrc* pUnit, int nSkill, D2AiTickStrc* pTick)
{
    const int bCombat = pTick->bCombat;
    D2UnitStrc* pTarget = pTick->pTarget;
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nSkill);
    if (!pSkillsTxt)
        return 0;
    if (!sub_000000014043E200(reinterpret_cast<Object_140EF5AA0*>(pGame), pOwner, pUnit, nSkill))
        return 0;
    if (bCombat)
    {
        switch (pSkillsTxt->nAiType)
        {
        case 4:
        case 13:
            break;
        default:
            return 0;
        }
    }
    else
    {
        switch (pSkillsTxt->nAiType)
        {
        case 4:
        case 13:
            return 0;
        }
    }
    if (pSkillsTxt->nAiType == 1 && pSkillsTxt->nState > 0 && sub_0000000140255660(pUnit, pSkillsTxt->nState))
        return 0;
    if (!pTarget)
    {
        switch (pSkillsTxt->nAiType)
        {
        case 2:
        case 4:
        case 5:
        case 11:
        case 12:
        case 13:
            return 0;
        }
    }
    if (pSkillsTxt->nAiType == 2)
    {
        if (pSkillsTxt->nState > 0 && sub_0000000140255660(pUnit, pSkillsTxt->nState))
            return 0;
        if (pSkillsTxt->nAuraState > 0 && sub_0000000140255660(pTarget, pSkillsTxt->nAuraState))
            return 0;
    }
    if (pSkillsTxt->aFlags[0] & 4 && pSkillsTxt->nState > 0 && sub_0000000140255660(pUnit, pSkillsTxt->nState))
    {
        StatList* pStatList = reinterpret_cast<StatList*>(sub_000000014020EC20(reinterpret_cast<Unit_14020EC20*>(pUnit), pSkillsTxt->nState));
        if (pStatList && STATLIST_GetStatValue(pGame->nItemsTxtVersion, pStatList, pSkillsTxt->aAuraStat[0], 0) >= 3)
            return 0;
    }
    return 1;
}
