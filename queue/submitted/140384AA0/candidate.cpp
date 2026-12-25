#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2SkillRecordStrc
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillRecordStrc* pSkillsTxt;          // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x34 - 0x10];
    unsigned char nSkillMode;                  // 0x34
    char unk0x35[0x40 - 0x35];
    int nSkillLevel;                        // 0x40
    char unk0x44[0x4C - 0x44];
    int nOwnerGUID;                         // 0x4C
    char unk0x50[4];
    int nCharges;                           // 0x54
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
    char unk0x08[0x18 - 0x08];
    D2SkillStrc* pUsedSkill;                // 0x18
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
struct D2MonsterDataStrc
{
    D2MonStatsTxt* pMonstatsTxt;            // 0x00
    char unk0x08[0x30 - 0x08];
    D2AiControlStrc* pAiControl;            // 0x30
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
};
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x10 - 0x08];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x28 - 0x18];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x38 - 0x30];
    D2PathStrc* pPath;                      // 0x038
    char unk0x40[0x100 - 0x40];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x124 - 0x108];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    unsigned int dwOwnerGUID;              // 0x12C
    char unk0x130[0x1BD - 0x130];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct CountNode
{
    CountNode* pNext;                       // 0x00
    short nKey;                             // 0x08
    int nValue;                             // 0x0C
};
struct CountMap
{
    unsigned long long nBuckets;            // 0x00
    CountNode** ppBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    CountNode* Find(long long nKey) const
    {
        if (!ppBuckets)
            return 0;
        CountNode** ppSlot = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (CountNode* pNode = *ppSlot; pNode && (short)nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x16C - 0x107];
    unsigned int nSkillUseCounter;                   // 0x16C
    int frame;                              // 0x170
    char unk0x174[0x176F0 - 0x174];
    unsigned char bTurnDone;                // 0x176F0
    CountMap tCounts;                       // 0x176F8
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x28 - 0x08];
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
};
struct D2DataTablesStrc
{
    char unk0x000[0xF60];
    int nMonStatsTxtRecordCount;            // 0xF60
    char unk0xF64[0x14E0 - 0xF64];
    int* pLimit_1500;                       // 0x14E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
struct Record_1400670E0
{
    char unk0x000[0x1C4];
    short nSkill[8];                        // 0x1C4
};

Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
// The callee's body stands here because the link knew which registers it leaves alone.
// 0x00000001403838E0
static __declspec(noinline) int sub_00000001403838E0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    CountNode* pNode = pGame->tCounts.Find((short)pUnit->dwClassId);
    if (!pNode)
        return 0;
    return pNode->nValue;
}
void sub_0000000140383970(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCount);   // 0x0000000140383970
// iblis: differs the same object, seen through the types this unit names
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0
int AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkill, D2UnitStrc* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
int SKILLS_GetBonusSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x000000014024B130
// iblis: differs the same object, seen through the types this unit names
int SKILLS_StartSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nLevel, int bSkipMana);   // 0x0000000140365D70
void sub_00000001403660C0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nLevel, int a5, int a6, int a7);   // 0x00000001403660C0
int sub_0000000140366020(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nLevel);   // 0x0000000140366020

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline const int& Max(const int& a, const int& b)
{
    return a >= b ? a : b;
}

inline const int& Min(const int& a, const int& b)
{
    return b < a ? b : a;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

// Whether the monster's record names the skill.
inline int AIUTIL_MonsterHasSkill(D2UnitStrc* pUnit, int nSkillId)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return 0;
    Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->nItemsTxtVersion, pUnit->dwClassId);
    if (!pRecord)
        return 0;
    for (int i = 0; i < 8; ++i)
    {
        if (pRecord->nSkill[i] == nSkillId)
            return 1;
    }
    return 0;
}

// The skill's highest level that isn't bound to an item's charges, one of the unit's own before one an item gives.
inline D2SkillStrc* SKILLS_GetHighestLevelSkill(D2UnitStrc* pUnit, const int& nSkillId, int bCharges)
{
    D2SkillListStrc* pList = pUnit->pSkills;
    if (!pList)
        return nullptr;
    D2SkillStrc* pSkill = pList->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pBest = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && (bCharges || !pSkill->nCharges))
        {
            if (!pBest)
                pBest = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pBest = pSkill;
            else if (pBest->nOwnerGUID != -1 && pSkill->nSkillLevel > pBest->nSkillLevel)
                pBest = pSkill;
        }
    }
    return pBest;
}

struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int sub_0000000140447D00(unsigned char nVersion, int nMonsterId, D2ActiveRoomStrc* pRoom, int nX, int nY, int nArg6);   // 0x0000000140447D00

inline D2AiControlStrc* AIGENERAL_GetAiControl(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1 || !pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}

inline int AITHINK_GetParam(D2UnitStrc* pUnit, int nParam)
{
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControl(pUnit);
    if (!pAiControl)
        return 0;
    switch (nParam)
    {
    case 1:
        return pAiControl->dwAiParam[0];
    case 2:
        return pAiControl->dwAiParam[1];
    case 3:
        return pAiControl->dwAiParam[2];
    }
    return 0;
}

inline void AITHINK_SetParam(D2UnitStrc* pUnit, int nParam, int nValue)
{
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControl(pUnit);
    if (!pAiControl)
        return;
    switch (nParam)
    {
    case 1:
        pAiControl->dwAiParam[0] = nValue;
        break;
    case 2:
        pAiControl->dwAiParam[1] = nValue;
        break;
    case 3:
        pAiControl->dwAiParam[2] = nValue;
        break;
    }
}

inline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    const unsigned long long nNext = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)nNext;
    pSeed->nHighSeed = (unsigned int)(nNext >> 32);
    return pSeed->nLowSeed;
}

inline int SEED_RollBetween(D2SeedStrc* pSeed, int nMin, int nMax)
{
    if (nMax <= nMin)
        return nMin;
    const unsigned int nRange = nMax - nMin;
    if (nRange & (nRange - 1))
        return nMin + SEED_Roll(pSeed) % nRange;
    return nMin + (SEED_Roll(pSeed) & (nRange - 1));
}

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nXPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nXPos;
        return 0;
    }
}

inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nYPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nYPos;
        return 0;
    }
}

inline short MONSTERS_ValidateMonsterId(unsigned char nVersion, int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount)
        return nMonsterId;
    return -1;
}

// Uses the monster's second skill once its wait is over, as long as the skill's count allows.
// 0x0000000140384AA0
int sub_0000000140384AA0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam, int nTurn)
{
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    if (!AIUTIL_MonsterHasSkill(pUnit, pMonStatsTxt->nSkill[1]))
        return 0;
    D2SeedStrc* pSeed = &pUnit->pSeed;
    const int nLimit = pMonStatsTxt->wAiParam[5][2];
    const int nUsed = sub_00000001403838E0(pGame, pUnit);
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkill(pUnit, pMonStatsTxt->nSkill[1], 0);
    pSkill->nSkillMode = 1;
    if (nUsed < nLimit)
    {
        const int nNextTurn = AITHINK_GetParam(pUnit, 1);
        if (!nNextTurn)
        {
            const int nMin = pMonStatsTxt->wAiParam[6][2];
            const int nMax = pMonStatsTxt->wAiParam[7][2];
            const int nWait = nTurn + SEED_RollBetween(pSeed, nMin, nMax);
            AITHINK_SetParam(pUnit, 1, nWait);
        }
        else if (nNextTurn <= nTurn)
        {
            AITHINK_SetParam(pUnit, 1, 0);
            const int nY = UNITS_GetY(pUnit);
            const int nX = UNITS_GetX(pUnit);
            D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
            const int nMonsterId = MONSTERS_ValidateMonsterId(pGame->nVersion, 528);
            const unsigned char nVersion = pGame->nVersion;
            if (sub_0000000140447D00(nVersion, nMonsterId, pRoom, nX, nY, 0) && pSkill)
            {
                if (AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], nullptr, 0, 0, 0))
                {
                    sub_0000000140383970(pGame, pUnit, 1);
                    return 1;
                }
            }
        }
    }
    return 0;
}
