#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char p10[0x4];
    unsigned int nFlags;                    // 0x14
    char p18[0xC];
    int nParam1;                            // 0x24
    int nParam2;                            // 0x28
    int nTargetType;                        // 0x2C
    int nTargetGUID;                          // 0x30
    char p34[0xC];
    int nLevel;                             // 0x40
    char p3C[0x8];
    int nOwnerGUID;                         // 0x4C
    char p48[0x4];
    int nCharges;                           // 0x54
};
struct D2SkillHolderStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2DynamicPathStrc
{
    char p00[0x2];
    unsigned short nX;                      // 0x02
    char p04[0x2];
    unsigned short nY;                      // 0x06
    char p08[0x8];
    unsigned short nAimX;                // 0x10
    unsigned short nAimY;                // 0x12
    char p14[0xC];
    D2ActiveRoomStrc* pRoom;                // 0x20
    char p28[0x48];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    char p08[0x8];
    int nX;                                 // 0x10
    int nPosY;                                 // 0x14
};
struct D2StatListStrc
{
    char p00[0x1C];
    int nFlags;                             // 0x1C
    int nStateId;                           // 0x20
    float fDelay;                           // 0x24
    char p28[0x40];
    D2StatListStrc* pNext;                  // 0x68
    char p70[0x60];
    D2StatListStrc* first;                  // 0xD0
    D2StatListStrc* second;                 // 0xD8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    char p0C[0x2C];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char p40[0x48];
    D2StatListStrc* stats;                  // 0x88
    char p90[0x70];
    D2SkillHolderStrc* pHolder;             // 0x100
    char p108[0x20];
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x91];
    unsigned char tableIndex;               // 0x1BD
};
struct D2GameStrc;
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
int SKILLS_CheckIfCanLeapTo(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int* pX, int* pY);   // 0x000000014024DA30
int sub_000000014023C940(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014023C940
int UNITS_IsInMeleeRange(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x000000014023C6E0
int sub_000000014036A470(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014036A470
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x0000000140226030
int sub_00000001402641F0(D2ActiveRoomStrc* pRoom, unsigned short nFromX, unsigned short nFromY, unsigned short* pToX, unsigned short* pToY, int nPattern, unsigned int nMask);   // 0x00000001402641F0
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x0000000140264740
void SUNIT_SetUninterruptable(D2UnitStrc* pUnit, int bSet);   // 0x000000014032EBF0
// iblis: differs the same parameters, under the types this unit uses

int sub_0000000140427B70(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x0000000140427B70
// iblis: differs the same records under the type names this unit uses
void SKILLS_StunMonster(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014036A180
struct Tables_140428DA0
{
    char p00[0x298];
    int nStates;                            // 0x298
};
struct D2DataTablesSlotStrc
{
    Tables_140428DA0* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct Record_140180910
{
    char p00[0x12];
    unsigned char nStateFlags;              // 0x12
};
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

__forceinline Tables_140428DA0* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

__forceinline unsigned int* StateBits(D2StatListStrc* pStats)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xAF0);
}

__forceinline void EnableState(D2UnitStrc* pUnit, int nState)
{
    if (nState < 0)
        return;
    D2_ASSERT(pUnit);
    if (nState < GetTables(GetVersion(pUnit))->nStates)
    {
        D2StatListStrc* pStats = pUnit->stats;
        if (pStats && pStats->nFlags < 0 && nState < 511)
        {
            const unsigned long long nIndex = static_cast<unsigned long long>(nState) >> 5;
            const unsigned int nMask = 1u << (unsigned(nState) & 31);
            const unsigned int nOld = StateBits(pStats)[nIndex];
            StateBits(pStats)[nIndex] = nOld | nMask;
            if (!(nOld & nMask))
            {
                const unsigned char nVersion = pUnit->tableIndex;
                const unsigned long long nOffset = (GetTables(nVersion)->nStates + 31) / 32;
                StateBits(pStats)[nIndex + nOffset] |= nMask;
                Record_140180910* pRecord = sub_0000000140180910(nVersion, nState);
                if (pRecord && (pRecord->nStateFlags & 2))
                    pUnit->secondaryFlags |= 8;
            }
        }
        sub_0000000140262540(pUnit);
    }
}

inline int CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    default:
        return 0;
    case 0:
    case 1:
    case 3:
        if (nState < GetTables(pUnit->tableIndex)->nStates)
        {
            D2StatListStrc* pStats = pUnit->stats;
            if (!pStats)
                return 0;
            if (pStats->nFlags >= 0)
                return 0;
            return (StateBits(pStats)[unsigned(nState) >> 5] & (1u << (unsigned(nState) & 31))) != 0;
        }
        return 0;
    }
}

// The unit's own copy of a skill, or else the highest one an item gives.
inline D2SkillStrc* GetSkill(D2UnitStrc* pUnit, int nSkillId)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pHolder)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pHolder->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pBest = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nCharges == 0)
        {
            if (!pBest)
                pBest = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pBest = pSkill;
            else if (pBest->nOwnerGUID != -1 && pSkill->nLevel > pBest->nLevel)
                pBest = pSkill;
        }
    }
    return pBest;
}

__forceinline D2DynamicPathStrc* GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline D2UnitStrc* GetTarget(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2DynamicPathStrc* pPath = GetPath(pUnit);
    D2UnitStrc* pTarget = pPath ? pPath->pTargetUnit : nullptr;
    if (pTarget == pUnit)
        return nullptr;
    return pTarget;
}

inline int GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}

inline int GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nPosY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

inline void SetTargetPoint(D2DynamicPathStrc* pPath, int nX, int nY)
{
    if (!pPath)
        return;
    pPath->nAimX = static_cast<unsigned short>(nX);
    pPath->nAimY = static_cast<unsigned short>(nY);
    pPath->pTargetUnit = nullptr;
}

struct Point
{
    int x;
    int y;
};

inline bool CanLeap(D2UnitStrc* pUnit, D2UnitStrc* pTarget, Point* pTo)
{
    int nX;
    int nY;
    if (!SKILLS_CheckIfCanLeapTo(pUnit, pTarget, &nX, &nY))
        return false;
    pTo->x = nX;
    pTo->y = nY;
    return true;
}

inline bool CanWalk(D2UnitStrc* pUnit, D2DynamicPathStrc* pPath, int nX, int nY)
{
    unsigned short nToX = static_cast<unsigned short>(nX);
    unsigned short nToY = static_cast<unsigned short>(nY);
    const int nPattern = PATH_GetUnitCollisionPattern(pUnit);
    const int nFromY = GetY(pUnit);
    const int nFromX = GetX(pUnit);
    return sub_00000001402641F0(pPath->pRoom, nFromX, nFromY, &nToX, &nToY, nPattern, 0) != 0;
}

// Starts a leaping attack: strikes at once when the unit can't leap but the target is within reach, or else marks where
// it lands, keeps the point and target in the skill and sets the leaping state. A target in state 54 is stunned.
// 0x0000000140428DA0
int sub_0000000140428DA0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillStrc* pSkill = GetSkill(pUnit, nSkillId);
    if (!pSkill)
        return 0;
    D2UnitStrc* pTarget = GetTarget(pGame, pUnit);
    Point tTo;
    if (!CanLeap(pUnit, pTarget, &tTo))
    {
        const int nReach = sub_000000014023C940(pUnit, pTarget);
        if (!pTarget || !UNITS_IsInMeleeRange(pUnit, pTarget, nReach, nullptr))
            return 0;
        sub_000000014036A470(pGame, pUnit, pTarget);
        return 1;
    }
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return 0;
    D2DynamicPathStrc* pPath = GetPath(pUnit);
    const int nX = tTo.x;
    const int nY = tTo.y;
    if (!CanWalk(pUnit, pPath, nX, nY))
        return 0;
    COLLISION_SetMaskWithPattern(pRoom, nX, nY, PATH_GetUnitCollisionPattern(pUnit), 0x80);
    SUNIT_SetUninterruptable(pUnit, 1);
    pSkill->nParam1 = nX;
    pSkill->nParam2 = nY;
    if (pTarget)
    {
        pSkill->nTargetType = pTarget->dwUnitType;
        pSkill->nTargetGUID = pTarget->id;
    }
    else
    {
        pSkill->nTargetType = 6;
    }
    if (pUnit->dwUnitType == 1)
    {
        pSkill->nFlags = 0x1080;
        SetTargetPoint(GetPath(pUnit), nX, nY);
    }
    else
    {
        sub_0000000140427B70(pGame, pUnit, pSkill);
    }
    EnableState(pUnit, 18);
    if (CheckState(pTarget, 54))
        SKILLS_StunMonster(pGame, pUnit, pTarget);
    return 1;
}
