#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2SkillsTxt
{
    char p00[0x25];
    unsigned char nFlags25;                 // 0x25
};
struct D2SkillStrc
{
    char p00[0x14];
    unsigned int nFlags;                    // 0x14
    int nFromX;                             // 0x18
    int nFromY;                             // 0x1C
    char p20[0x4];
    int nParam1;                            // 0x24
    int nParam2;                            // 0x28
    int nTargetType;                        // 0x2C
    int nTargetId;                          // 0x30
};
struct D2SkillHolderStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
    char p08[0x10];
    D2SkillStrc* pUsedSkill;                // 0x18
};
struct D2LevelStrc
{
    char p00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2RoomExStrc
{
    char p00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char p00[0x18];
    D2RoomExStrc* pRoomEx;                  // 0x18
};
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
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
    int mode;                               // 0x0C
    char p10[0x28];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char p40[0x48];
    D2StatListStrc* stats;                  // 0x88
    char p90[0x70];
    D2SkillHolderStrc* pHolder;             // 0x100
    char p108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int nUsedSkillOwner;                    // 0x12C
    char p130[0x48];
    int nCachedType;                        // 0x178
    int nCachedClass;                       // 0x17C
    int nCachedSizeX;                       // 0x180
    int nCachedSizeY;                       // 0x184
    char p188[0x35];
    unsigned char tableIndex;               // 0x1BD
};
struct D2GameStrc
{
    char p00[0x106];
    unsigned char tableIndex;               // 0x106
};
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_000000014026CF30(D2UnitStrc* pUnit);   // 0x000000014026CF30
D2SkillsTxt* sub_000000014006CD90(unsigned char nVersion, int nSkillId);   // 0x000000014006CD90
int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750
void sub_000000014042DB70(D2UnitStrc* pUnit, int nMode);   // 0x000000014042DB70
void sub_000000014042E440(D2UnitStrc* pUnit, D2GameStrc* pGame);   // 0x000000014042E440
void sub_000000014039B150(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg4, bool bArg5);   // 0x000000014039B150
void LOGMANAGER_WriteLogLine(const char* szFormat, ...);   // 0x00000001407D0360
int sub_000000014027E550(D2UnitStrc* pUnit);   // 0x000000014027E550
int sub_000000014027E600(D2UnitStrc* pUnit);   // 0x000000014027E600
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
D2ActiveRoomStrc* sub_00000001402ACDB0(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nArg3, int nSize, int nMask, int nMask2, int nArg7, int nArg8, int nArg9);   // 0x00000001402ACDB0
int sub_0000000140472E70(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int* pX, int* pY);   // 0x0000000140472E70
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x00000001402AC4B0
void SUNIT_SetUninterruptable(D2UnitStrc* pUnit, int bSet);   // 0x000000014037A2E0

// iblis: differs the same records under the type names this unit uses
int sub_0000000140473240(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x0000000140473240

struct Tables_1404732D0
{
    char p00[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    Tables_1404732D0* pDataTables;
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

__forceinline Tables_1404732D0* GetTables(unsigned char nVersion)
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

__forceinline D2DynamicPathStrc* GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

__forceinline D2UnitStrc* GetTarget(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2DynamicPathStrc* pPath = GetPath(pUnit);
    D2UnitStrc* pTarget = pPath ? pPath->pTargetUnit : nullptr;
    if (pTarget == pUnit)
        return nullptr;
    return pTarget;
}

__forceinline int GetUnitType(D2UnitStrc* pUnit) { D2_ASSERT(pUnit); return pUnit->dwUnitType; }

__forceinline int GetX(D2UnitStrc* pUnit)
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

__forceinline int GetY(D2UnitStrc* pUnit)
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

__forceinline void SetTargetPoint(D2DynamicPathStrc* pPath, int nX, int nY)
{
    if (!pPath)
        return;
    pPath->nAimX = static_cast<unsigned short>(nX);
    pPath->nAimY = static_cast<unsigned short>(nY);
    pPath->pTargetUnit = nullptr;
}

__forceinline bool IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit || (pUnit->dwFlagEx & 0x10000))
        return true;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 0x11;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 0xC;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}

__forceinline D2SkillStrc* GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pHolder)
        return nullptr;
    return pUnit->pHolder->pUsedSkill;
}

__forceinline void ClearUsedSkill(D2UnitStrc* pUnit)
{
    if (pUnit->pHolder)
        pUnit->pHolder->pUsedSkill = nullptr;
    pUnit->nUsedSkillOwner = -1;
}

__forceinline int GetSizeX(D2UnitStrc* pUnit)
{
    if (pUnit->nCachedType != pUnit->dwUnitType || pUnit->nCachedClass != pUnit->dwClassId)
    {
        pUnit->nCachedClass = pUnit->dwClassId;
        pUnit->nCachedType = pUnit->dwUnitType;
        pUnit->nCachedSizeX = sub_000000014027E550(pUnit);
        pUnit->nCachedSizeY = sub_000000014027E600(pUnit);
    }
    return pUnit->nCachedSizeX;
}

__forceinline void SetTargetPoint3(D2DynamicPathStrc* pPath, int nX, int nY, D2UnitStrc* pTarget)
{
    if (!pPath || !pTarget)
        return;
    pPath->nAimX = static_cast<unsigned short>(nX);
    pPath->nAimY = static_cast<unsigned short>(nY);
    pPath->pTargetUnit = nullptr;
}

__forceinline void SetTargetPoint2(int nX, int nY, D2DynamicPathStrc* pPath) { SetTargetPoint(pPath, nX, nY); }

__forceinline void SetPoint(D2UnitStrc* pUnit, int nX, int nY)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    if (!pUnit->pDynamicPath)
        return;
    pUnit->pDynamicPath->nAimX = static_cast<unsigned short>(nX);
    pUnit->pDynamicPath->nAimY = static_cast<unsigned short>(nY);
    pUnit->pDynamicPath->pTargetUnit = nullptr;
}

__forceinline void SetTarget(D2SkillStrc* pSkill, D2UnitStrc* pTarget)
{
    pSkill->nTargetType = pTarget->dwUnitType;
    pSkill->nTargetId = pTarget->id;
}

__forceinline void AttackInLeap(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2SkillStrc* pSkill)
{
    sub_000000014042DB70(pUnit, 4);
    sub_000000014042E440(pUnit, pGame);
    sub_000000014039B150(pGame, pUnit, pTarget, 0, true);
    if (!GetUsedSkill(pUnit))
    {
        LOGMANAGER_WriteLogLine("WARNING: Lost handle to hSkill in sMonsterAttackInLeap (%s:%d)", "", 0);
        return;
    }
    SetTarget(pSkill, pTarget);
}

__forceinline bool IsTown(D2ActiveRoomStrc* pRoom)
{
    switch (pRoom->pRoomEx->pLevel->nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    }
    return false;
}

__forceinline bool MayLeapTo(D2UnitStrc* pUnit, const int& nX, const int& nY, int nSkillId)
{
    D2SkillsTxt* pSkillsTxt = sub_000000014006CD90(pUnit->tableIndex, nSkillId);
    if (!pSkillsTxt)
        return false;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return false;
    pRoom = sub_000000014029DA80(pRoom, nX, nY);
    if (!pRoom)
        return false;
    if (!(pSkillsTxt->nFlags25 & 1) && IsTown(pRoom))
        return false;
    return true;
}

__forceinline D2ActiveRoomStrc* FindFreeSpotWithStep(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, int nArg5)
{
    return sub_00000001402ACDB0(pRoom, pCoord, 0, nSize, nMask, nMask, nArg5, 50, 1);
}

__forceinline bool FindFreeSpot(D2UnitStrc* pUnit, int* pX, int* pY)
{
    D2CoordStrc tCoord;
    tCoord.nX = *pX;
    tCoord.nY = *pY;
    if (!FindFreeSpotWithStep(UNITS_GetRoom(pUnit), &tCoord, GetSizeX(pUnit), 0x3C01, 0))
        return false;
    *pX = tCoord.nX;
    *pY = tCoord.nY;
    return true;
}

__forceinline bool GetPoint(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY)
{
    int nX;
    int nY;
    if (!sub_00000001403B4750(pGame, pUnit, &nX, &nY))
        return false;
    *pX = nX;
    *pY = nY;
    return true;
}

__forceinline bool GetFreePoint(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int* pX, int* pY)
{
    int nX;
    int nY;
    if (!sub_00000001403B4750(pGame, pUnit, &nX, &nY))
        return false;
    if (!MayLeapTo(pUnit, nX, nY, nSkillId))
        return false;
    if (!sub_0000000140472E70(pGame, pUnit, nSkillId, nSkillLevel, &nX, &nY))
        return false;
    *pX = nX;
    *pY = nY;
    return true;
}

__forceinline void GetXY(D2UnitStrc* pUnit, int* pX, int* pY)
{
    *pX = GetX(pUnit);
    *pY = GetY(pUnit);
}

// Starts a leap. A monster strikes its target first and leaps to the mirrored point behind it, a player leaps to a free
// point near the target. Marks the landing point, sets the leaping state and keeps the leap in the used skill.
// 0x00000001404732D0
int sub_00000001404732D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (!sub_000000014006CD90(pGame->tableIndex, nSkillId))
        return 0;
    D2SkillStrc* pSkill = GetUsedSkill(pUnit);
    if (!pSkill)
        return 0;
    const int nType = pUnit->dwUnitType;
    int nX;
    int nY;
    if (nType == 1)
    {
        D2UnitStrc* pTarget = GetTarget(pGame, pUnit);
        if (pTarget)
        {
            AttackInLeap(pGame, pUnit, pTarget, pSkill);
            if (IsDead(pUnit))
                return 0;
            D2UnitStrc* p = pTarget; nX = GetX(p);
            nY = GetY(p); p = pUnit;
            nX = 2 * nX - GetX(p);
            nY = 2 * nY - GetY(p);
        }
        else
        {
            int nToX;
            int nToY;
            if (!sub_00000001403B4750(pGame, pUnit, &nToX, &nToY))
            {
                ClearUsedSkill(pUnit);
                return 0;
            }
            pSkill->nTargetId = -1;
            nY = nToY;
            nX = nToX;
        }
        {
        D2CoordStrc tCoord;
        tCoord.nX = nX;
        tCoord.nY = nY;
        if (!FindFreeSpotWithStep(UNITS_GetRoom(pUnit), &tCoord, GetSizeX(pUnit), 0x3C01, 0))
        {
            ClearUsedSkill(pUnit);
            return 0;
        }
        nX = tCoord.nX;
        nY = tCoord.nY;
        }
    }
    else
    {
        int nToX;
        int nToY;
        if (!sub_00000001403B4750(pGame, pUnit, &nToX, &nToY))
            return 0;
        if (!MayLeapTo(pUnit, nToX, nToY, nSkillId))
            return 0;
        if (!sub_0000000140472E70(pGame, pUnit, nSkillId, nSkillLevel, &nToX, &nToY))
            return 0;
        nY = nToY;
        nX = nToX;
    }
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    pRoom = sub_000000014029DA80(pRoom, nX, nY);
    COLLISION_SetMaskWithPattern(pRoom, nX, nY, sub_000000014026CF30(pUnit), 0x80);
    SUNIT_SetUninterruptable(pUnit, 1);
    EnableState(pUnit, 18);
    if (!GetUsedSkill(pUnit))
    {
        LOGMANAGER_WriteLogLine("WARNING: Lost handle to hSkill in sBarStartLeap (%s:%d)", "", 0);
        return 1;
    }
    pSkill->nParam1 = nX;
    pSkill->nParam2 = nY;
    if (nType == 1)
    {
        pSkill->nFromX = GetX(pUnit);
        pSkill->nFromY = GetY(pUnit);
        D2UnitStrc* pTarget = GetTarget(pGame, pUnit);
        if (pTarget)
        {
            SetTarget(pSkill, pTarget);
            SetTargetPoint(GetPath(pUnit), nX, nY);
        }
        pSkill->nFlags = 0x80;
        return 1;
    }
    sub_0000000140473240(pGame, pUnit, pSkill);
    return 1;
}
