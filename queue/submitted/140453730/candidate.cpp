#include "D2Assert.h"
#include <algorithm>
#include "D2R/SkillLevel.h"

struct D2UnitStrc;
struct D2SkillListStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    int nState;                             // 0x20
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1300];
    int nRecords_1300;                      // 0x1300
    char unk0x1304[0x1FC];
    int* pLimit_1500;                       // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Record_1401B7560
{
    char unk0x00[0x112];
    signed char nPetType;                   // 0x112
    char unk0x113[0x7D];
    int nCalc0x190;                         // 0x190
    int dwCalc2;                         // 0x194
};
struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    int nSkillMode;                         // 0x10
    char unk0x14[0x24];
    int nSkillLevel;                        // 0x38
    char unk0x3C[0x8];
    int nOwnerGUID;                         // 0x44
    char unk0x48[0x4];
    int bExcludeFromHighest;                // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2DamageStrc
{
    char unk0x000[0x134];
    int nAmount;                            // 0x134
    char unk0x138[0xC];
    int nEffectParam;                       // 0x144
};
struct BloodOathHitContext
{
    int nAmount;                            // 0x00
    int nRemaining;                         // 0x04
    int nEffectParam;                       // 0x08
    int unk0x0C;                            // 0x0C
    D2UnitStrc* pSource;                    // 0x10
};
struct Object_1402019A0;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
struct Game_140291B00;
struct Entry_140291B00;
int sub_0000000140292180(Game_140291B00* pGame, Entry_140291B00* pEntry, int nFlags);   // 0x0000000140292180
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
void sub_0000000140365260(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pfCallback, void* pContext);   // 0x0000000140365260
void sub_00000001403653F0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pfCallback, void* pContext, int nPetType);   // 0x00000001403653F0
int sub_0000000140365630(D2UnitStrc* pUnit);   // 0x0000000140365630
int sub_0000000140365710(D2UnitStrc* pUnit, int nPetType);   // 0x0000000140365710
void sub_00000001404535B0_ApplyBloodOathHit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, BloodOathHitContext* pContext);   // 0x00000001404535B0

inline int SKILLS_EvaluateCalc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

inline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    if (!pUnit->pSkills)
        return nullptr;
    for (D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            return pSkill;
    }
    return nullptr;
}

inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nSkillLevel;
    if (!bBonus || pSkill->nOwnerGUID != -1)
        return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nItemsTxtVersion));
    nLevel += sub_0000000140292180(reinterpret_cast<Game_140291B00*>(pUnit), reinterpret_cast<Entry_140291B00*>(pSkill), 0);
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nItemsTxtVersion));
}

inline const int& D2_LowerRef(const int& a, const int& b)
{
    return b < a ? b : a;
}

__forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

inline int D2_Max(int a, int b)
{
    return a > b ? a : b;
}

// Shares part of the damage a player takes among the player's pets: of the skill's pet type, or all of them, up to the count the skill
// allows, and up to all of it.
// 0x0000000140453730
int sub_0000000140453730(D2GameStrc* pGame, int nEvent, D2UnitStrc* pUnit, D2UnitStrc* pAttacker, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel)
{
    if (!pUnit || !pDamage || !pAttacker)
        return 0;
    if (pUnit->dwUnitType != 0 || (pUnit->dwFlagEx & 0x10000) || pUnit->mode == 0 || pUnit->mode == 17)
        return 0;
    if (pDamage->nAmount <= 0)
        return 0;
    int nLevel = nSkillLevel;
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, nSkillId, -1);
    if (pSkill)
        nLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1);
    const int nMaxPets = SKILLS_EvaluateCalc(pGame, pUnit, pSkillsTxt->dwCalc2, nSkillId, nLevel);
    if (nMaxPets <= 0)
        return 0;
    const int nPetType = pSkillsTxt->nPetType;
    const bool bPetType = nPetType > 0 && nPetType < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nRecords_1300;
    int nPets = bPetType ? sub_0000000140365710(pUnit, nPetType) : sub_0000000140365630(pUnit);
    if (nPets <= 0)
        return 0;
    int nPercent = SKILLS_EvaluateCalc(pGame, pUnit, pSkillsTxt->nCalc0x190, nSkillId, nLevel);
    if (nPercent <= 0)
        return 0;
    nPercent = std::min(nPercent, 100);
    if (nPets > nMaxPets)
        nPets = nMaxPets;
    const int nShared = DATATBLS_ApplyRatio(pDamage->nAmount, nPercent, 100);
    pDamage->nAmount = D2_Max(pDamage->nAmount - nShared, 0);
    BloodOathHitContext tContext;
    tContext.nAmount = nShared / nPets;
    tContext.nRemaining = nPets;
    tContext.nEffectParam = pDamage->nEffectParam;
    tContext.pSource = pAttacker;
    if (bPetType)
        sub_00000001403653F0(pGame, pUnit, sub_00000001404535B0_ApplyBloodOathHit, &tContext, nPetType);
    else
        sub_0000000140365260(pGame, pUnit, sub_00000001404535B0_ApplyBloodOathHit, &tContext);
    return 1;
}
