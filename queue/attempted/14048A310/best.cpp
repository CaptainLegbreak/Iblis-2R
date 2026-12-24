#include "D2Assert.h"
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
    int dwAnimMode;                         // 0x00C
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
struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
    char unk0x02[0x32];
    signed char nAuraTargetState;           // 0x34
};
struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    unsigned char nSkillMode;                    // 0x10
    char _unk0x14[0x24];
    int nSkillLevel;                        // 0x38
    char _unk0x3C[0x8];
    int nOwnerGUID;                         // 0x44
    char _unk0x48[0x4];
    int bExcludeFromHighest;                // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
    D2SkillStrc* pLeftSkill;                // 0x08
    D2SkillStrc* pRightSkill;               // 0x10
};
struct D2MonStatsTxt
{
    char unk0x000[0x90];
    short nAiParam1[3];                     // 0x090
    short nAiParam2[3];                     // 0x096
    short nAiParam3[3];                     // 0x09C
    short nAiParam4[3];                     // 0x0A2
    short nAiParam5[3];                     // 0x0A8
    char unk0x0AE[0x10];
    short wAiParam8;                        // 0x0BE
    char unk0x0C0[0x104];
    short nSkill1;                          // 0x1C4
    char unk0x1C6[0xE];
    unsigned char nSkill1Mode;                 // 0x1D4
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x8];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x8];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;                 // 0x28
    char unk0x30[0xC];
    unsigned char nDifficulty;              // 0x3C
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
    char unk0x2D4[0x122C];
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

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    return static_cast<unsigned int>(lSeed);
}

inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromSkillId(D2UnitStrc* pUnit, int nSkillId)
{
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pHighestLevelSkill = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->bExcludeFromHighest == 0)
        {
            if (!pHighestLevelSkill)
                pHighestLevelSkill = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pHighestLevelSkill = pSkill;
            else if (pHighestLevelSkill->nOwnerGUID != -1 && pSkill->nSkillLevel > pHighestLevelSkill->nSkillLevel)
                pHighestLevelSkill = pSkill;
        }
    }
    return pHighestLevelSkill;
}

// noalias: the image keeps what this wrote to the caller's locals in registers across the later calls
__declspec(noalias) D2UnitStrc* sub_0000000140415470(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pDistance, int* pCombat);   // 0x0000000140415470
int UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkill, D2UnitStrc* pTarget, int nX, int y, unsigned char bFlag);   // 0x000000014042C430
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x000000014042C5B0
int sub_0000000140488A30(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam, int bCountDown);   // 0x0000000140488A30

struct Record_1401B7560
{
    char unk0x00[0x84];
    int auraRange;                          // 0x84
    char unk0x88[0x108];
    int aCalcs[41];                         // 0x190
    int nAiDelayCalc;                       // 0x234
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
int sub_0000000140292180(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x0000000140292180
int sub_000000014042C800(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bFlag, short nPathType);   // 0x000000014042C800
// iblis: differs the image moves the third argument as a 64-bit pointer here; the units that declare it int pass a constant 0
int sub_000000014042CD00(void* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps, int nFlag);   // 0x000000014042CD00
int sub_00000001404B0570(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nMode, int nArg5, int nArg6, unsigned char nArg7);   // 0x00000001404B0570
int sub_00000001404B10C0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2UnitStrc* pOwner, int bCombat, int nUnused, int nArg7, int nArg8);   // 0x00000001404B10C0
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
D2UnitStrc* sub_0000000140466400(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nRange);   // 0x0000000140466400
int sub_0000000140283680(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x0000000140283680
struct Unit;
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x0000000140256210
int MaxMana(Unit* pUnit);   // 0x0000000140256270
struct StatList;
struct StatRecord;
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402CADB0
D2UnitStrc* sub_00000001403B6460(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nUnused, int nSkillLevel);   // 0x00000001403B6460

__forceinline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill)
{
    if (pSkill)
    {
        int nLevel = pSkill->nSkillLevel;
        if (pSkill->nOwnerGUID == -1)
            nLevel += sub_0000000140292180(pUnit, pSkill, 0);
        return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nItemsTxtVersion));
    }
    return 0;
}


inline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return SEED_RollRandomNumber(&pUnit->pSeed) % 100;
}


inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

inline bool SUNIT_IsAlive(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return false;
    if (pUnit->dwFlagEx & 0x10000)
        return false;
    switch (pUnit->dwUnitType)
    {
    case 0:
        if (pUnit->dwAnimMode == 0 || pUnit->dwAnimMode == 17)
            return false;
        return true;
    case 1:
        if (pUnit->dwAnimMode == 0 || pUnit->dwAnimMode == 12)
            return false;
        return true;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return false;
        return true;
    }
}

inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}

inline int SKILLS_Calc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

struct UnitEvent
{
    unsigned char nType;                    // 0x00
    char unk0x01[0x37];
    UnitEvent* pNextUnitEvent;              // 0x38
};
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020

inline int D2_Max(int a, int b)
{
    if (b < a) { return a; } else { return b; }
}

inline int D2_Min(int a, int b)
{
    return a < b ? a : b;
}

inline int D2_Clamp(int nValue, int nMin, int nMax)
{
    if (nValue > nMin)
        return nValue < nMax ? nValue : nMax;
    return nMin;
}

struct D2SkillInfoStrc;
int sub_000000014048A0C0(void* pContext, D2UnitStrc* pUnit, D2SkillStrc* pSkill, D2SkillInfoStrc** ppInfo);   // 0x000000014048A0C0
void sub_000000014028FEF0(D2UnitStrc* pUnit, int nSkillId, int nLevel, int nMode, int nDropped);   // 0x000000014028FEF0
int sub_0000000140489D80(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOwner, D2SkillStrc* pSkill, int nSkillId, int nArg6, D2AiTickParamStrc* pParams);   // 0x0000000140489D80
D2SkillStrc* sub_000000014028FD60(D2UnitStrc* pUnit, int nSkillId);   // 0x000000014028FD60
void sub_000000014028F470(D2UnitStrc* pUnit, int nSkillId, int nArg3);   // 0x000000014028F470
int sub_00000001402D7410(D2UnitStrc* pUnit);   // 0x00000001402D7410
struct Unit_14029D900;
int sub_000000014029D900(Unit_14029D900* pUnit, unsigned int nItemType);   // 0x000000014029D900

inline void EVENT_DeleteEvents(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    if (!pUnit)
        return;
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNextUnitEvent;
        if (pEvent->nType == nType)
            sub_0000000140335020(pGame, pEvent);
    }
}

inline D2SkillStrc* SKILLS_GetSkillByIdQa(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    D2SkillStrc* pSkill = pUnit->pSkills ? pUnit->pSkills->pFirstSkill : nullptr;
    goto test;
next:
    if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
        return pSkill;
    pSkill = pSkill->pNextSkill;
test:
    if (pSkill)
        goto next;
    return nullptr;
}

inline D2SkillStrc* SKILLS_FindListSkillO(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    while (true)
    {
        if (!pSkill)
            return nullptr;
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            break;
        pSkill = pSkill->pNextSkill;
    }
    return pSkill;
}

inline D2SkillStrc* SKILLS_GetSkillByIdO(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    D2SkillStrc* pSkill = SKILLS_FindListSkillO(pUnit, nSkillId, nOwnerGUID);
    if (pSkill)
        return pSkill;
    return nullptr;
}

inline D2SkillStrc* SKILLS_GetSkillByIdT(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    D2SkillStrc* pSkill = pUnit->pSkills ? pUnit->pSkills->pFirstSkill : nullptr;
    while (true)
    {
        if (!pSkill)
            return nullptr;
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            break;
        pSkill = pSkill->pNextSkill;
    }
    return pSkill;
}

inline int SKILLS_GetSkillId(D2SkillStrc* pSkill)
{
    if (!pSkill)
        return 0;
    return pSkill->pSkillsTxt->nSkillId;
}

inline int UNITS_GetWeaponRange(D2UnitStrc* pUnit)
{
    int nRange = (sub_00000001402D7410(pUnit) != 0) + 1;
    if (pUnit->dwUnitType == 0 && (nRange == 1 || sub_000000014029D900(reinterpret_cast<Unit_14029D900*>(pUnit), 39)))
        return 1;
    return nRange;
}

inline int SKILLS_GetRange(D2UnitStrc* pUnit, D2SkillStrc* pSkill)
{
    if (!pSkill->pSkillsTxt)
        return 0;
    int nRange = pSkill->pSkillsTxt->nAuraTargetState;
    if (nRange == 3)
        nRange = UNITS_GetWeaponRange(pUnit);
    return nRange;
}

// Gives the unit the skill at the level, when it hasn't got it yet.
inline void SKILLS_AddSkill(D2UnitStrc* pUnit, int nSkillId, int nLevel)
{
    D2SkillStrc* pSkill = SKILLS_GetSkillByIdT(pUnit, nSkillId, -1);
    if (!pSkill)
        pSkill = sub_000000014028FD60(pUnit, nSkillId);
    if (pSkill)
        pSkill->nSkillLevel = nLevel;
    sub_000000014028F470(pUnit, nSkillId, 0);
}

__forceinline void AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam, D2SkillStrc* pSkill, int nSkillId, D2UnitStrc* pTarget)
{
    UseSkill(pGame, pUnit, pSkill->nSkillMode, pSkill->pSkillsTxt->nSkillId, pTarget, 0, 0, 0);
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    const int nSkillLevel = D2_Max(SKILLS_GetSkillLevel(pUnit, pSkill), 1);
    pAiTickParam->pAiControl->dwAiParam[0] = pGame->dwGameFrame + SKILLS_Calc(pGame, pUnit, pSkillsTxt->nAiDelayCalc, nSkillId, nSkillLevel) / 3 + 18;
}

inline D2SkillStrc* SKILLS_GetOrAddSkill(D2UnitStrc* pUnit, int nSkillId)
{
    D2SkillStrc* pSkill = SKILLS_GetSkillByIdO(pUnit, nSkillId, -1);
    if (!pSkill)
    {
        SKILLS_AddSkill(pUnit, nSkillId, 1);
        pSkill = SKILLS_GetSkillByIdQa(pUnit, nSkillId, -1);
    }
    return pSkill;
}

// The turn of a follower that fights with the two skills its owner has chosen: learns them, picks one or the plain attack, and uses it.
// 0x000000014048A310
void sub_000000014048A310(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2MonStatsTxt* pMonStatsTxt;
pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    const int nTargetDistance = pAiTickParam->nTargetDistance;
    const long long bCombat = pAiTickParam->bCombat;
    EVENT_DeleteEvents(pGame, pUnit, 2);
    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
    if (!pOwner)
    {
        sub_000000014042C5B0(pGame, pUnit, 100);
        return;
    }
    const int nMaxPoints = D2_Clamp(pAiTickParam->pMonstatsTxt->wAiParam8, 1, 0x100);
    pAiTickParam->pAiControl->dwAiParam[1] += -1 - pMonStatsTxt->nAiParam4[nDifficulty];
    if (pAiTickParam->pAiControl->dwAiParam[1] < 0 || pAiTickParam->pAiControl->dwAiParam[1] > 64 * nMaxPoints)
        pAiTickParam->pAiControl->dwAiParam[1] = 0;
    const int nOwnerDistance = UNITS_GetDistanceToOtherUnit(pUnit, pOwner);
    if (nTargetDistance > pMonStatsTxt->nAiParam1[nDifficulty] || nOwnerDistance > pMonStatsTxt->nAiParam2[nDifficulty])
        pTarget = nullptr;
    // the callee never reads its sixth argument and the image doesn't set it: what was passed isn't known
    if (sub_00000001404B10C0(pGame, pUnit, pTarget, pOwner, bCombat, 0, 0, 6))
        return;
    if (pTarget)
    {
        D2SkillStrc* pOwnerRightSkill = pOwner->pSkills->pRightSkill;
        D2SkillStrc* pOwnerLeftSkill = pOwner->pSkills->pLeftSkill;
        auto t15_54 = pOwnerRightSkill && pOwnerLeftSkill;
if (t15_54)
        {
            const int nRightSkillId = pOwnerRightSkill->pSkillsTxt->nSkillId;
            const int nLeftSkillId = pOwnerLeftSkill->pSkillsTxt->nSkillId;
            // the callee never reads its first argument and the image doesn't set it: what was passed isn't known
            const int nRightLevel = sub_000000014048A0C0(nullptr, pOwner, pOwnerRightSkill, reinterpret_cast<D2SkillInfoStrc**>(pAiTickParam));
            const int nLeftLevel = sub_000000014048A0C0(nullptr, pOwner, pOwnerLeftSkill, reinterpret_cast<D2SkillInfoStrc**>(pAiTickParam));
            // the callee never reads its last argument and the image doesn't set it: what was passed isn't known
            sub_000000014028FEF0(pUnit, nRightSkillId, nRightLevel, 0, 0);
            sub_000000014028FEF0(pUnit, nLeftSkillId, nLeftLevel, 0, 0);
            D2SkillStrc* pRightSkill = SKILLS_GetSkillByIdT(pUnit, nRightSkillId, -1);
            D2SkillStrc* pLeftSkill = SKILLS_GetSkillByIdT(pUnit, nLeftSkillId, -1);
            if (pRightSkill && pLeftSkill)
            {
                D2SkillStrc* pSkill = SEED_RollRandomNumber(&pUnit->pSeed) & 1 ? pLeftSkill : pRightSkill;
                { int nSkillId = SKILLS_GetSkillId(pSkill);
                long long nChance = pMonStatsTxt->nAiParam3[nDifficulty] - 2 * D2_Max(pAiTickParam->pAiControl->dwAiParam[2], 1);
                if (nChance <= 5)
                    nChance = 5;
                if (nChance >= 100)
                    nChance = 100;
                if (bCombat && AI_RollPercentage(pUnit) < nChance)
                {
                    pSkill = SKILLS_GetSkillByIdT(pUnit, 0, -1);
                    nSkillId = 0;
                }
                // the callee never reads its sixth argument and the image doesn't set it: what was passed isn't known
                if (!sub_0000000140489D80(pGame, pUnit, pOwner, pSkill, nSkillId, 0, pAiTickParam))
                {
                    pSkill = pSkill == pLeftSkill ? pRightSkill : pLeftSkill;
                    if (!sub_0000000140489D80(pGame, pUnit, pOwner, pSkill, SKILLS_GetSkillId(pSkill), 0, pAiTickParam))
                    {
                        pSkill = SKILLS_GetOrAddSkill(pUnit, 0);
                    }
                }
                if (pSkill)
                {
                    const int nUsedSkillId = pSkill->pSkillsTxt->nSkillId;
                    if (SKILLS_GetRange(pUnit, pSkill) == 1)
                    {
                        if (bCombat)
                            AITACTICS_UseSkill(pGame, pUnit, pAiTickParam, pSkill, nUsedSkillId, pTarget);
                        else
                            sub_000000014042C800(pGame, pUnit, pTarget, 15, 0, 0, 1, 0);
                    }
                    else
                    {
                        AITACTICS_UseSkill(pGame, pUnit, pAiTickParam, pSkill, nUsedSkillId, pTarget);
                    }
                    return;
                } }
            }
        }
    }
    sub_000000014042C5B0(pGame, pUnit, 25);
}
