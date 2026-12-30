#include "D2Assert.h"
struct StatList;
struct StatRecord;
struct D2SkillsTxt
{
    char pad00[0x24];
    unsigned char aFlags[4];                // 0x24
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
};
struct SkillList
{
    void* p00;                              // 0x00
    D2SkillStrc* pLeft;                     // 0x08
    D2SkillStrc* pRight;                    // 0x10
    D2SkillStrc* used;                     // 0x18
};
struct Unit
{
    int dwUnitType;                         // 0x000
    int nClassId;                           // 0x004
    unsigned int id;                        // 0x008
    int mode;                         // 0x00C
    char pad010[0x78];
    StatList* stats;                        // 0x088
    char pad090[0x70];
    SkillList* pSkills;                     // 0x100
    char pad108[0x24];
    int nTargetIndex;                            // 0x12C
    char pad130[0x8D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2UnitStrc;
struct D2GameStrc
{
    char pad000[0x16C];
    int nSkillUseCounter;                        // 0x16C
    int nFrame;                             // 0x170
};
int sub_00000001402F3250(Unit* pUnit, D2SkillStrc** ppSkill, int nX, int nY, int* pMode, void* pExtra);   // 0x00000001402F3250
int sub_0000000140334450(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2SkillStrc* pSkill, int nFlags);   // 0x0000000140334450
// iblis: differs the fourth argument is the skill, a pointer, here
void STATLIST_SetUnitStat(Unit* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStatId);   // 0x00000001400DD5D0
int BaseStat(StatList* pStats, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
struct ModeStart_140339700
{
    void (*pfnStart)(D2GameStrc* pGame, Unit* pUnit, int nMode, int nX, int nY);   // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
extern ModeStart_140339700 g_0000000141572470[];   // 0x0000000141572470

inline bool IsUsingSkill(Unit* pUnit)
{
    bool bUsing = false;
    switch (pUnit->mode)
    {
    case 4:
    case 9:
    case 19:
        bUsing = true;
        break;
    case 13:
    {
        D2SkillStrc* pSkill = pUnit->pSkills ? pUnit->pSkills->used : nullptr;
        D2SkillsTxt* pRecord = pSkill ? pSkill->pSkillsTxt : nullptr;
        bUsing = pRecord && (pRecord->aFlags[0] & 0x10);
        break;
    }
    }
    return bUsing;
}
inline int GetBaseStat(Unit* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    if (!pUnit->stats)
        return 0;
    return BaseStat(pUnit->stats, nStat << 16, pRecord);
}
inline int GetNextCastId(D2GameStrc* pGame)
{
    pGame->nSkillUseCounter = pGame->nSkillUseCounter == 0x7FFFFFFE ? 1 : pGame->nSkillUseCounter + 1;
    return pGame->nSkillUseCounter;
}
inline void SetUsedSkill(Unit* pUnit, D2SkillStrc* pSkill, int nTargetIndex)
{
    if (pUnit->pSkills)
        pUnit->pSkills->used = pSkill;
    pUnit->nTargetIndex = nTargetIndex;
}

// Puts a player into a mode at a place, with a skill when one is given; not 0 when it may not.
// 0x0000000140339700
int sub_0000000140339700(D2GameStrc* pGame, Unit* pUnit, D2SkillStrc* pSkill, int nMode, int nX, int nY, int nFlags, void* pExtra)
{
    D2_ASSERT(pGame);
    int nResult = 0;
    if (pSkill)
    {
        int nNewMode = nMode;
        nResult = sub_00000001402F3250(pUnit, &pSkill, nX, nY, &nNewMode, &pExtra);
        if (nResult)
            return nResult;
        nMode = nNewMode;
    }
    D2SkillStrc* const used = pSkill;
    nResult = sub_0000000140334450(pGame, reinterpret_cast<D2UnitStrc*>(pUnit), nMode, used, nFlags);
    if (nResult)
        return nResult;
    if (IsUsingSkill(pUnit))
        STATLIST_SetUnitStat(pUnit, 183, pGame->nFrame, 0);
    if (used)
        STATLIST_SetUnitStat(pUnit, 328, GetBaseStat(pUnit, 328) + 1, 0);
    if (used)
        SetUsedSkill(pUnit, used, GetNextCastId(pGame));
    g_0000000141572470[nMode].pfnStart(pGame, pUnit, nMode, nX, nY);
    return nResult;
}
