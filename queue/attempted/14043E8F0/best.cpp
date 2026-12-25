#include "D2Assert.h"
struct D2GameStrc;
struct D2SkillsTxt { short nSkillId; };
struct D2SkillStrc
{
    D2SkillsTxt* pTxt;                      // 0x00
    D2SkillStrc* pNext;                     // 0x08
    char pad10[0x30];
    int nLevel;                             // 0x40
    char pad44[8];
    int nOwnerItemId;                       // 0x4C
    int nCharges;                           // 0x50
    int nChargeKind;                        // 0x54
};
struct D2SkillListStrc { D2SkillStrc* pFirst; };
struct Owner_14043E8F0
{
    char pad00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int nId;                                // 0x68
    int nType;                              // 0x6C
};
struct MonsterData_14043E8F0
{
    char pad00[0x30];
    Owner_14043E8F0* pOwner;                 // 0x30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char pad004[0x0C];
    MonsterData_14043E8F0* pMonsterData;     // 0x010
    char pad018[0x100 - 0x18];
    D2SkillListStrc* pSkills;               // 0x100
    char pad108[0x1BD - 0x108];
    unsigned char nDataSet;                 // 0x1BD
};
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short wAiParam[8][3];                   // 0x90
    char unk0xC0[0x1C4 - 0xC0];
    short nSkill[8];                        // 0x1C4
    unsigned char nSkillMode[8];            // 0x1D4
};
struct D2AiControlStrc
{
    int nState;                             // 0x00
    char unk0x04[0x44 - 0x04];
    int dwAiParam[3];                       // 0x44
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x20 - 0x18];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x38 - 0x30];
    unsigned char nDifficulty;              // 0x38
};
struct Limits_14043E8F0 { int nMaxLevel; };
struct D2DataTablesStrc
{
    char pad0000[0x14E0];
    Limits_14043E8F0* pLimits14E0;           // 0x14E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
D2UnitStrc* sub_000000014032BC80(D2GameStrc*,int,int);   // 0x000000014032BC80
int sub_000000014024B130(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x000000014024B130

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline D2UnitStrc* GetSummoner_14043E8F0(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    Owner_14043E8F0* pOwner = pUnit->pMonsterData->pOwner;
    if (!pOwner || !pOwner->pGame)
        return nullptr;
    return sub_000000014032BC80(pOwner->pGame, pOwner->nType, pOwner->nId);
}
inline D2SkillStrc* FindSkill_14043E8F0(D2UnitStrc* pUnit, unsigned short nSkillId)
{
    D2SkillStrc* pBest = nullptr;
    if (pUnit->pSkills)
    {
        for (D2SkillStrc* pSkill = pUnit->pSkills->pFirst; pSkill; pSkill = pSkill->pNext)
        {
            if (pSkill->pTxt->nSkillId == static_cast<short>(nSkillId) && pSkill->nChargeKind == 0)
            {
                if (!pBest)
                    pBest = pSkill;
                else if (pSkill->nOwnerItemId == -1)
                    pBest = pSkill;
                else if (pBest->nOwnerItemId != -1 && pSkill->nLevel > pBest->nLevel)
                    pBest = pSkill;
            }
        }
    }
    return pBest;
}
inline const int& Min(const int& a, const int& b) { return b < a ? b : a; }
inline const int& Max(const int& a, const int& b) { return a < b ? b : a; }
inline int GetLevel_14043E8F0(D2UnitStrc* pUnit, D2SkillStrc* pSkill)
{
    int nLevel = pSkill->nLevel;
    if (pSkill->nOwnerItemId == -1)
        nLevel += sub_000000014024B130(pUnit, pSkill, 0);
    const Limits_14043E8F0* pLimits = DATATBLS_GetDataTables(pUnit->nDataSet)->pLimits14E0;
    if (nLevel <= 0) nLevel = 0;
    return *(nLevel < pLimits->nMaxLevel ? &nLevel : &pLimits->nMaxLevel);
}

// Sets the skill level a summoned monster fights with to that of its master's skill.
// 0x000000014043E8F0
void sub_000000014043E8F0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pTick)
{
    D2AiControlStrc* pAiControl = pTick->pAiControl;
    pAiControl->dwAiParam[2] = 1;
    D2UnitStrc* pOwner = GetSummoner_14043E8F0(pUnit);
    if (!pOwner)
        return;
    const unsigned short nSkillId = pTick->pMonstatsTxt->wAiParam[7][0];
    D2SkillStrc* pSkill = FindSkill_14043E8F0(pOwner, nSkillId);
    if (pSkill)
        pAiControl->dwAiParam[2] = GetLevel_14043E8F0(pOwner, pSkill);
}
