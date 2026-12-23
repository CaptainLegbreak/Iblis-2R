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
    char p34[0x4];
    int nLevel;                             // 0x38
    char p3C[0x8];
    int nOwnerGuid;                         // 0x44
    char p48[0x4];
    int nCharges;                           // 0x4C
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
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
int sub_00000001402949F0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int* pX, int* pY);   // 0x00000001402949F0
int sub_00000001402838E0(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001402838E0
int sub_0000000140283680(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x0000000140283680
int sub_00000001403B61A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001403B61A0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x000000014026CF30
int sub_00000001402ABF60(D2ActiveRoomStrc* pRoom, unsigned short nFromX, unsigned short nFromY, unsigned short* pToX, unsigned short* pToY, int nPattern, unsigned int nMask);   // 0x00000001402ABF60
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x00000001402AC4B0
void SUNIT_SetUninterruptable(D2UnitStrc* pUnit, int bSet);   // 0x000000014037A2E0

int sub_0000000140473240(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x0000000140473240
// iblis: differs the same records under the type names this unit uses
void sub_00000001403B5EB0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001403B5EB0
struct Tables_140474470
{
    char p00[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    Tables_140474470* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct Record_1401B75D0
{
    char p00[0x12];
    unsigned char nStateFlags;              // 0x12
};
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

__forceinline Tables_140474470* GetTables(unsigned char nVersion)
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
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xB30);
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
                Record_1401B75D0* pRecord = sub_00000001401B75D0(nVersion, nState);
                if (pRecord && (pRecord->nStateFlags & 2))
                    pUnit->secondaryFlags |= 8;
            }
        }
        sub_00000001402AA2B0(pUnit);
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
            else if (pSkill->nOwnerGuid == -1)
                pBest = pSkill;
            else if (pBest->nOwnerGuid != -1 && pSkill->nLevel > pBest->nLevel)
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
    sub_0000000140378760(pGame, pUnit);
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
    if (!sub_00000001402949F0(pUnit, pTarget, &nX, &nY))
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
    return sub_00000001402ABF60(pPath->pRoom, nFromX, nFromY, &nToX, &nToY, nPattern, 0) != 0;
}

// Starts a leaping attack: strikes at once when the unit can't leap but the target is within reach, or else marks where
// it lands, keeps the point and target in the skill and sets the leaping state. A target in state 54 is stunned.
// 0x0000000140474470
int sub_0000000140474470(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillStrc* pSkill = GetSkill(pUnit, nSkillId);
    if (!pSkill)
        return 0;
    D2UnitStrc* pTarget = GetTarget(pGame, pUnit);
    Point tTo;
    if (!CanLeap(pUnit, pTarget, &tTo))
    {
        const int nReach = sub_00000001402838E0(pUnit, pTarget);
        if (!pTarget || !sub_0000000140283680(pUnit, pTarget, nReach, nullptr))
            return 0;
        sub_00000001403B61A0(pGame, pUnit, pTarget);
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
        sub_0000000140473240(pGame, pUnit, pSkill);
    }
    EnableState(pUnit, 18);
    if (CheckState(pTarget, 54))
        sub_00000001403B5EB0(pGame, pUnit, pTarget);
    return 1;
}
