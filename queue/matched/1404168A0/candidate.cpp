#include "D2Assert.h"
#include <string.h>

struct D2UnitStrc;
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
    char unk0x08[0x8];
    unsigned short wTargetX;                // 0x10
    unsigned short nAimY;                // 0x12
    char unk0x14[0x5C];
    D2UnitStrc* pTargetUnit;                // 0x70
    char unk0x78[0x44];
    unsigned char nDistance;                // 0xBC
    unsigned char nLevel;             // 0xBD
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
struct D2MissileDataStrc
{
    char unk0x00[0x10];
    short nTotalFrames;                           // 0x10
    float flCurrentFrame;                          // 0x14
};
struct D2UsedSkillStrc
{
    char unk0x00[0x24];
    int nParam;                          // 0x24
};
struct D2SkillListStrc
{
    char unk0x00[0x18];
    D2UsedSkillStrc* pUsedSkill;            // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    union
    {
        D2MonsterDataStrc* pMonsterData;    // 0x010
        D2MissileDataStrc* pMissileData;    // 0x010
    };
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
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x2D0
    char unk0x2D4[0xE8C];
    int nMissilesTxtRecordCount;            // 0x1160
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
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
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x37];
    UnitEvent* next;                        // 0x38
};
void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0

inline void D2GAME_EVENTS_Delete(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType)
{
    if (!pUnit)
        return;
    UnitEvent* pEvent = pUnit->pLinkedUnits;
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->next;
        if (pEvent->type == nEventType)
            sub_00000001402EB5B0(pGame, pEvent);
        pEvent = pNext;
    }
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return false;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    if (nState >= DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStatesTxtRecordCount)
        return false;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return false;
    if (pStatList->dwFlags >= 0)
        return false;
    const unsigned int nBits = reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xAF0)[nState >> 5];
    return (nBits & (1u << (nState & 31))) != 0;
}

struct Object_1401B5340;
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240

inline int SKILLS_Calc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_000000014028D240(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

struct MissileParams
{
    unsigned int dwFlags;                   // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    D2UnitStrc* pTarget;                    // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nTargetX;                           // 0x2C
    int nTargetY;                           // 0x30
    int nGfxArg;                            // 0x34
    int nVel;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    int nLoops;                             // 0x44
    char unk0x48[0x14];
    int nFrames;                            // 0x5C
    char unk0x60[0x8];
    int nCastId;                            // 0x68
    char unk0x6C[0x4];
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    int nField78 = 0;                       // 0x78
    char unk0x7C[0x10];
    bool bField8C = false;                  // 0x8C
    int nField90 = 0;                       // 0x90
};
struct D2SkillsTxt
{
    char unk0x00[0x68];
    short wSrvMissileA;                      // 0x68
    char unk0x6A[0x12A];
    int dwCalc2;                         // 0x194
};
struct Record_1400C5F30
{
    char unk0x00[0x60];
    int nOuterVelocity;                             // 0x60
    char unk0x64[0x5C];
    unsigned char nVel;                // 0xC0
    unsigned char nVelLev;           // 0xC1
};
struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nMissile);   // 0x00000001400C5F30
int sub_0000000140236BE0(D2UnitStrc* pUnit);   // 0x0000000140236BE0
int sub_0000000140236C40(D2UnitStrc* pUnit);   // 0x0000000140236C40
struct Unit_140237D10;
struct Link_140237D10;
void sub_0000000140237D10(Unit_140237D10* pUnit, Link_140237D10* pTarget);   // 0x0000000140237D10
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
struct D2MissileStrc;
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x00000001403AEEA0
struct Context;
struct Unit;
struct Param1_14042CEE0 { Unit* value; };
void sub_000000014042CEE0(Context* pSkillsTxtRecord, Param1_14042CEE0 pUnit);   // 0x000000014042CEE0

inline D2UsedSkillStrc* SKILLS_GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return nullptr;
    return pUnit->pSkills->pUsedSkill;
}

__forceinline D2DynamicPathStrc* UNITS_GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

// Swaps the unit's target for the place where the target stands.
inline void SUNIT_TargetPlaceOfTarget(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2DynamicPathStrc* pPath = UNITS_GetPath(pUnit);
    if (!pPath)
        return;
    D2UnitStrc* pTarget = nullptr;
    if (pPath->pTargetUnit != pUnit)
        pTarget = pPath->pTargetUnit;
    if (!pTarget)
        return;
    const int nY = UNITS_GetYPosition(pTarget);
    const int nX = UNITS_GetXPosition(pTarget);
    pPath->wTargetX = nX;
    pPath->nAimY = nY;
    pPath->pTargetUnit = nullptr;
    sub_0000000140237D10(reinterpret_cast<Unit_140237D10*>(pUnit), reinterpret_cast<Link_140237D10*>(pTarget));
}

inline int D2_Clamp(int nValue, int nMin, int nMax)
{
    nValue = nValue > nMin ? nValue : nMin;
    if (nValue < nMax)
        return nValue;
    return nMax;
}

inline void MISSILE_SetTotalFrames(D2UnitStrc* pMissile, int nTotalFrames)
{
    if (pMissile->dwUnitType == 3 && pMissile->pMissileData)
        pMissile->pMissileData->nTotalFrames = D2_Clamp(nTotalFrames, -32768, 32767);
}

inline void MISSILE_SetCurrentFrame(D2UnitStrc* const& pMissile, float flCurrentFrame)
{
    if (pMissile->dwUnitType == 3 && pMissile->pMissileData)
        pMissile->pMissileData->flCurrentFrame = flCurrentFrame;
}

inline void PATH_SetMaxDistance(D2DynamicPathStrc* pPath, unsigned char nDistance)
{
    if (!pPath)
        return;
    if (nDistance >= 77)
        nDistance = 77;
    pPath->nLevel = nDistance;
    pPath->nDistance = nDistance;
}

// Launches the skill's missile from the unit at the place it aims at, with the range that the skill gives it, and sets when the unit goes on.
// 0x00000001404168A0
int sub_00000001404168A0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxt = reinterpret_cast<D2SkillsTxt const*>(sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId));
    if (!pSkillsTxt)
        return 0;
    const int nMissile = pSkillsTxt->wSrvMissileA;
    if (nMissile <= 0 || nMissile >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nMissilesTxtRecordCount)
        return 0;
    Record_1400C5F30* pMissilesTxt = sub_00000001400C5F30(pGame->nItemsTxtVersion, nMissile);
    if (!pMissilesTxt)
        return 0;
    D2UsedSkillStrc* pUsedSkill = SKILLS_GetUsedSkill(pUnit);
    if (!pUsedSkill)
        return 0;
    SUNIT_TargetPlaceOfTarget(pGame, pUnit);
    MissileParams tParams;
    memset(&tParams, 0, sizeof(tParams));
    tParams.dwFlags = 0x25;
    tParams.pOwner = pUnit;
    tParams.nX = UNITS_GetXPosition(pUnit);
    tParams.nY = UNITS_GetYPosition(pUnit);
    tParams.nSkill = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nMissile = nMissile;
    tParams.nVel = pMissilesTxt->nVel + nSkillLevel * pMissilesTxt->nVelLev / 8;
    tParams.nTargetX = sub_0000000140236BE0(pUnit);
    tParams.nTargetY = sub_0000000140236C40(pUnit);
    D2UnitStrc* pMissile = Create(pGame, reinterpret_cast<D2MissileStrc*>(&tParams));
    if (pMissile)
    {
        int nRange = SKILLS_Calc(pGame, pUnit, pSkillsTxt->dwCalc2, nSkillId, nSkillLevel);
        nRange += pMissilesTxt->nOuterVelocity;
        PATH_SetMaxDistance(UNITS_GetPath(pMissile), nRange);
        MISSILE_SetTotalFrames(pMissile, nRange);
        MISSILE_SetCurrentFrame(pMissile, static_cast<float>(nRange * 40));
    }
    sub_000000014042CEE0(reinterpret_cast<Context*>(const_cast<D2SkillsTxt*>(pSkillsTxt)), Param1_14042CEE0{ reinterpret_cast<Unit*>(pUnit) });
    if (pGame->dwGameFrame < pUsedSkill->nParam && STATES_CheckState(pUnit, 12))
    {
        D2GAME_EVENTS_Delete(pGame, pUnit, 1);
        Event(pGame, pUnit, 0, pGame->dwGameFrame + 3, nullptr, 0, 0, 0);
    }
    else
    {
        D2GAME_EVENTS_Delete(pGame, pUnit, 0);
        Event(pGame, pUnit, 2, pGame->dwGameFrame + 13, nullptr, 0, 0, 0);
    }
    return 1;
}
