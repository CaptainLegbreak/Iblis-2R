#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SkillListStrc;
struct D2StatListStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2DynamicPathStrc
{
    union
    {
        unsigned int dwPrecisionX;
        struct { unsigned short nOffsetX, nX; };
    };                                      // 0x000
    union
    {
        unsigned int dwPrecisionY;
        struct { unsigned short nOffsetY, nY; };
    };                                      // 0x004
    char p008[0x8];
    unsigned short nAimX;                   // 0x010
    unsigned short nAimY;                   // 0x012
    char p014[0x2C];
    D2UnitStrc* pUnit;                      // 0x040
    unsigned int dwFlags;                   // 0x048
    int nStepCount;                         // 0x04C
    int nSkillId;                          // 0x050
    int nPreviousType;                      // 0x054
    char p058[0xC];
    int nVelocity;                          // 0x064
    char p068[0x8];
    D2UnitStrc* pTargetUnit;                // 0x070
    char p078[0x28];
    int bCollisionValid;                          // 0x0A0
    int nPreviousSpeed;                  // 0x0A4
    int nMaxVelocity;                       // 0x0A8
    char p0AC[0x10];
    unsigned char nDistance;                 // 0x0BC
    unsigned char nLevel;                      // 0x0BD
    char p0BE[0x1];
    unsigned char nBF;                      // 0x0BF
    char p0C0[0x4];
    int nDirOffset;                         // 0x0C4
};
struct D2StaticPathStrc
{
    char p000[0x10];
    int nX;                                 // 0x010
    int nPosY;                              // 0x014
};
struct D2AiControlStrc
{
    char p000[0x60];
    D2GameStrc* pGame;                      // 0x060
    int dwOwnerGUIDEx;                      // 0x068
    int nOwnerType;                         // 0x06C
};
struct D2MonsterDataStrc
{
    char p000[0x38];
    D2AiControlStrc* pAiControl;            // 0x038
};
struct D2MissileDataStrc
{
    char p000[0x30];
    int nParam1;                           // 0x030
    int nParam2;                           // 0x034
};
struct D2ClientStrc;
struct D2PlayerDataStrc
{
    char p000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    union { D2MonsterDataStrc* pMonsterData; D2MissileDataStrc* pMissileData; D2PlayerDataStrc* pPlayerData; };// 0x010
    char p018[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };// 0x038
    char p040[0xC];
    int n4C;                  // 0x04C
    int n50;                          // 0x050
    char p054[0x10];
    int nFrameCountPrecise;                 // 0x064
    char p068[0x2];
    unsigned char n6A;             // 0x06A
    char p06B[0x1D];
    D2StatListStrc* stats;                  // 0x088
    char p090[0x48];
    void* pUnkD8;                           // 0x0D8
    char p0E0[0x20];
    D2SkillListStrc* pSkills;               // 0x100
    char p108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    int nNode;                              // 0x130
    char p134[0x14];
    UnitEvent* pEvents;                     // 0x148
    char p150[0x6D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2SkillStrc
{
    char p000[0x14];
    unsigned int nFlags;                    // 0x14
    char p018[0xC];
    int nParam1;                           // 0x24
    int nParam2;                           // 0x28
    int nTargetType;                        // 0x2C
    int nTargetGUID;                        // 0x30
};
struct D2SkillListStrc
{
    char p000[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};
struct UnitEvent
{
    unsigned char type;                    // 0x00
    char p001[0x37];
    UnitEvent* pNextUnitEvent;              // 0x38
};
struct Record_14006CAE0
{
    char p000[0x32];
    short nBaseId;                          // 0x32
    char p034[0x34];
    short nVelocity;                        // 0x68
};
struct UnitRecord
{
    char p000[0x3C];
    unsigned char speed;            // 0x3C
};
struct D2DataTablesStrc
{
    char p000[0xF98];
    int nMonsterCount;                      // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct D2ActiveRoomStrc;
struct D2PathPointStrc
{
    unsigned int nX;                        // 0x00
    unsigned int dwPrecisionY;                        // 0x04
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_000000014028BBE0(D2DynamicPathStrc* pPath, D2PathPointStrc tPoint, D2ActiveRoomStrc* pHintRoom);   // 0x000000014028BBE0
void sub_000000014026B2A0(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nArg3, int nArg4);   // 0x000000014026B2A0
// iblis: differs the same objects under the type names this unit uses

Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
UnitRecord* sub_0000000140078690(unsigned char nVersion, int nId);   // 0x0000000140078690
void sub_000000014026CC80(D2DynamicPathStrc* pPath, int nFlags);   // 0x000000014026CC80
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x000000014026CF30
void COLLISION_ResetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nCollisionPattern, int nCollisionMask);   // 0x00000001402AC750
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
enum Switch;
void SUNIT_SetUninterruptable(D2UnitStrc* pUnit, Switch bSet);   // 0x000000014037A2E0
bool Drain(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nFlags, bool bKnockback);   // 0x000000014039B150
static const int gaPathTypeFlags[20] = { 0x21900, 0x1900, 0, 0, 0x60000, 0, 0, 0x21900, 0x1E600, 0x1E800, 0x60000, 0x1E604, 0, 0x100, 0x60000, 0x800, 0, 0x16800, 0, 0 };   // 0x0000000141728470
static const int gaOffsetForPathType[20] = { 0, 0, 0, 0, 0, 2, -2, 0, 0, 0, 0, 0, -4, 0, 0, 0, 0, 0, 0, 0 };   // 0x0000000141728420

inline void SetAnimFrame(D2UnitStrc* pUnit, int nFrame)
{
    pUnit->n4C = (pUnit->n4C & 0xFF) + (nFrame << 8);
    pUnit->n50 = pUnit->n4C;
}

// The body of 0x000000014026CD40, with the flags its table holds for the type.
__forceinline void SetPathType(D2DynamicPathStrc* pPath, int type, unsigned int nFlags)
{
    if ((nFlags & 0x2000) && !(pPath->dwFlags & 0x4000))
        pPath->nPreviousType = pPath->nSkillId;
    if ((nFlags & 0x8000) && !(pPath->dwFlags & 0x10000))
        pPath->nPreviousSpeed = pPath->bCollisionValid;
    pPath->dwFlags = (pPath->dwFlags & 0xFFF800FF) | nFlags;
    pPath->nSkillId = type;
    pPath->nDirOffset = 0;
    D2_ASSERT(pPath->nPreviousType != 11);
    D2_ASSERT(pPath->nPreviousType != 8);
}

// The same with the tables read: the type lies past their end.
__forceinline void SetTableType(D2DynamicPathStrc* pPath, int type)
{
    if ((gaPathTypeFlags[type] & 0x2000) && !(pPath->dwFlags & 0x4000))
        pPath->nPreviousType = pPath->nSkillId;
    if ((gaPathTypeFlags[type] & 0x8000) && !(pPath->dwFlags & 0x10000))
        pPath->nPreviousSpeed = pPath->bCollisionValid;
    pPath->dwFlags &= 0xFFF800FF;
    pPath->dwFlags |= gaPathTypeFlags[type];
    pPath->nDirOffset = gaOffsetForPathType[type];
    pPath->nSkillId = type;
    D2_ASSERT(pPath->nPreviousType != 11);
    D2_ASSERT(pPath->nPreviousType != 8);
}

__forceinline D2SkillStrc* SKILLS_GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills ? pUnit->pSkills->pUsedSkill : nullptr;
}

__forceinline void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int type)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pEvents; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNextUnitEvent;
        if (pEvent->type == type)
            sub_0000000140335020(pGame, pEvent);
    }
}

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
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

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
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

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

__forceinline int MONSTERS_Validate(int nVersion, int nId)
{
    if (nId < 0 || nId >= DATATBLS_GetDataTables(static_cast<unsigned char>(nVersion))->nMonsterCount)
        return -1;
    return nId;
}

__forceinline int MONSTERS_GetClassBaseId(D2UnitStrc* pUnit)
{
    int nId = pUnit->dwClassId;
    Record_14006CAE0* pMonStatsTxt = sub_000000014006CAE0(pUnit->tableIndex, nId);
    if (pMonStatsTxt)
        nId = pMonStatsTxt->nBaseId;
    return nId;
}

__forceinline short MONSTERS_GetBaseId(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType == 1 ? MONSTERS_Validate(pGame->nItemsTxtVersion, MONSTERS_GetClassBaseId(pUnit)) : -1;
}

__forceinline int UNITS_GetBaseVelocity(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 0)
    {
        UnitRecord* pRecord = sub_0000000140078690(pUnit->tableIndex, pUnit->dwClassId);
        if (pRecord)
            return pRecord->speed << 8;
    }
    else if (pUnit->dwUnitType == 1)
    {
        Record_14006CAE0* pMonStatsTxt = sub_000000014006CAE0(pUnit->tableIndex, pUnit->dwClassId);
        if (pMonStatsTxt)
            return pMonStatsTxt->nVelocity << 8;
    }
    return 0x600;
}

__forceinline void PATH_SetVelocity(D2DynamicPathStrc* pPath, int nVelocity)
{
    if (pPath->pUnit && pPath->pUnit->pSkills && pPath->pUnit->pSkills->pUsedSkill && (pPath->pUnit->pSkills->pUsedSkill->nFlags & 0x1000))
        return;
    if (nVelocity != pPath->bCollisionValid)
        pPath->nStepCount = 15;
    pPath->bCollisionValid = nVelocity;
    pPath->nMaxVelocity = nVelocity;
}

// A leap: hits in its attack's own frame, sets the path to the landing point off at the start, and after the landing either
// stops or, for one kind of monster, slides on past the target.
// 0x0000000140476AA0
int sub_0000000140476AA0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2SkillStrc* pSkill = SKILLS_GetUsedSkill(pUnit);
    if (!pSkill)
        return 0;
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
        return 0;
    EVENT_DeleteEvent(pGame, pUnit, 1);
    if (pUnit->n6A == 2)
    {
        pUnit->n6A = 0;
        D2UnitStrc* pTarget = sub_00000001403772D0(pGame, pSkill->nTargetType, pSkill->nTargetGUID);
        if (pTarget)
            Drain(pGame, pUnit, pTarget, 0, true);
        return 1;
    }
    const unsigned int nFlags = pSkill->nFlags;
    const int nX = pSkill->nParam1;
    const int nY = pSkill->nParam2;
    if (nFlags & 0x100)
    {
        if (UNITS_GetXPosition(pUnit) == nX && UNITS_GetYPosition(pUnit) == nY)
        {
            pSkill->nFlags = 0;
            SUNIT_SetUninterruptable(pUnit, static_cast<Switch>(0));
            const int nPattern = PATH_GetUnitCollisionPattern(pUnit);
            D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
            COLLISION_ResetMaskWithPattern(pRoom, nX, nY, nPattern, 0x100);
            sub_000000014026CC80(pPath, 0x100);
            pPath->nVelocity = 0x3C01;
            SetTableType(pPath, 101);
            if (pUnit->dwUnitType == 1 && MONSTERS_GetBaseId(pGame, pUnit) == 78)
            {
                D2UnitStrc* pTarget = sub_00000001403772D0(pGame, pSkill->nTargetType, pSkill->nTargetGUID);
                if (pTarget)
                {
                    pSkill->nFlags = 1;
                    SetAnimFrame(pUnit, 12);
                    pUnit->nFrameCountPrecise = ((pUnit->nFrameCountPrecise >> 8) + 1) * 256;
                    D2PathPointStrc tCenter;
                    tCenter.nX = (pPath->dwPrecisionX & 0xFFFF0000) + 0x8000;
                    tCenter.dwPrecisionY = (pPath->dwPrecisionY & 0xFFFF0000) + 0x8000;
                    sub_000000014028BBE0(pPath, tCenter, nullptr);
                    pPath->nDistance = 5;
                    pPath->nLevel = 5;
                    pPath->nBF = 0;
                    pPath->pTargetUnit = nullptr;
                    const int nAimX = nX + nX * 2 - UNITS_GetXPosition(pTarget) * 2;
                    const int nAimY = nY + nY * 2 - UNITS_GetYPosition(pTarget) * 2;
                    pPath->nAimX = nAimX;
                    pPath->nAimY = nAimY;
                    SetPathType(pPath, 8, 0x1E600);
                    sub_000000014026B2A0(pPath, pUnit, 0, 1);
                }
            }
        }
        else
        {
            SetAnimFrame(pUnit, MONSTERS_GetBaseId(pGame, pUnit) != 78 ? 0 : 8);
            pUnit->nFrameCountPrecise = ((pUnit->nFrameCountPrecise >> 8) + 1) * 256;
        }
        return 1;
    }
    if (nFlags & 0x80)
    {
        pSkill->nFlags = 0x101;
        pPath->nVelocity = 0;
        sub_000000014026CC80(pPath, 0);
        pPath->nAimX = nX;
        pPath->nAimY = nY;
        pPath->pTargetUnit = nullptr;
        SetPathType(pPath, 9, 0x1E800);
        PATH_SetVelocity(pPath, UNITS_GetBaseVelocity(pUnit));
        sub_000000014026B2A0(pPath, pUnit, 0, 1);
        return 1;
    }
    pSkill->nFlags = 0;
    return 1;
}
