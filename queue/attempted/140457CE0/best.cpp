// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
};

struct PointU_14028BD30
{
    unsigned x, y;
};
struct PointI_14028BD30
{
    int x, y;
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    D2CoordStrc tCoord;                     // 0x10
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
    char unk0x40[0xE4];
    unsigned int dwFlags;                   // 0x124
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2SkillsTxt
{
    char unk0x00[0x70];
    unsigned int dwAuraFilter;              // 0x070
    char unk0x74[0x12C];
    int nArcCalc;                           // 0x1A0
    int nCircleCalc;                        // 0x1A4
    int nRangeCalc;                         // 0x1A8
    char unk0x1AC[0xA1];
    unsigned char nSrcDam;                  // 0x24D
};

struct ArcAttack
{
    D2CoordStrc tOrigin;                    // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2SkillsTxt* pSkillsTxt;                // 0x10
    int nSkillId;                           // 0x18
    int nSkillLevel;                        // 0x1C
    int nMinDirection;                      // 0x20
    int nMaxDirection;                      // 0x24
    int nDamagePct;                         // 0x28
    unsigned char nField2C;                 // 0x2C
};

struct D2ActiveRoomStrc;
struct D2RoomPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};
struct D2AuraCallbackStrc;
typedef int (*AuraCallback)(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);
void sub_00000001403ACFE0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2RoomPositionStrc tPosition, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nFlags, int nUnused9, int nUnused10);   // 0x00000001403ACFE0
D2SkillsTxt* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct Game;
struct Skill;
bool sub_00000001403ACF10(Game* pGame, Object_1402019A0* pUnit, Skill* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x00000001403ACF10
int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750
void sub_000000014028BD30(PointU_14028BD30 from, PointU_14028BD30 to, PointI_14028BD30* step, unsigned* direction);   // 0x000000014028BD30
int sub_0000000140282B00(D2UnitStrc* pUnit);   // 0x0000000140282B00
int sub_0000000140457B80(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pTarget);   // 0x0000000140457B80

inline void UNITS_SetFlag40(D2UnitStrc* pUnit)
{
    if (pUnit)
        pUnit->dwFlags |= 0x40;
}

inline void UNITS_GetCoords(D2UnitStrc* pOwner, int* pX, int* pY)
{
    D2_ASSERT(pOwner);
    switch (pOwner->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        const D2CoordStrc tCoord = pOwner->pStaticPath->tCoord;
        *pX = tCoord.nX;
        *pY = tCoord.nY;
        break;
    default:
        if (pOwner->pDynamicPath)
        {
            *pX = pOwner->pDynamicPath->wPosX;
            *pY = pOwner->pDynamicPath->wPosY;
        }
        else
        {
            *pX = 0;
            *pY = 0;
        }
        break;
    }
}

inline D2CoordStrc UNITS_GetCoordStruct(D2UnitStrc* pUnit)
{
    D2CoordStrc tCoord = {};
    UNITS_GetCoords(pUnit, &tCoord.nX, &tCoord.nY);
    return tCoord;
}

inline unsigned PATH_ComputeDirection(int nX1, int nY1, int nX2, int nY2)
{
    PointI_14028BD30 tStep;
    unsigned nDirection;
    PointU_14028BD30 tFrom;
    PointU_14028BD30 tTo;
    tFrom.x = (nX1 << 16) + 0x8000;
    tFrom.y = (nY1 << 16) + 0x8000;
    tTo.x = (nX2 << 16) + 0x8000;
    tTo.y = (nY2 << 16) + 0x8000;
    sub_000000014028BD30(tFrom, tTo, &tStep, &nDirection);
    return nDirection;
}

inline int SKILLS_GetTargetCoords(D2GameStrc* pGame, D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
    int nX = 0;
    int nY = 0;
    const int bFound = sub_00000001403B4750(pGame, pUnit, &nX, &nY);
    pCoord->nX = nX;
    pCoord->nY = nY;
    return bFound;
}

// SKILLS_SrvDo164_Cleave: attacks every target near the unit that lies in an arc towards the skill's target; the skill gives the arc as so many slices of a circle.
// 0x0000000140457CE0
int sub_0000000140457CE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    D2CoordStrc tTarget;
    if (!SKILLS_GetTargetCoords(pGame, pUnit, &tTarget))
        return 0;
    UNITS_SetFlag40(pUnit);
    if (sub_00000001403ACF10(reinterpret_cast<Game*>(pGame), reinterpret_cast<Object_1402019A0*>(pUnit), reinterpret_cast<Skill*>(pSkillsTxt), nSkillId, nSkillLevel))
        return 1;
    const D2CoordStrc tCoord = UNITS_GetCoordStruct(pUnit);
    const int nDirection = PATH_ComputeDirection(tCoord.nX, tCoord.nY, tTarget.nX, tTarget.nY);
    const int nArc = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxt->nArcCalc, nSkillId, nSkillLevel);
    const int nCircle = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxt->nCircleCalc, nSkillId, nSkillLevel);
    const int nSlices = nArc > 0 ? nArc : 0;
    const int nAllSlices = nCircle > 0 ? nCircle : 0;
    if (!nSlices || !nAllSlices)
        return 1;
    int nMinDirection = nDirection;
    int nMaxDirection = nDirection;
    if (nSlices < nAllSlices)
    {
        const float fDirection = static_cast<float>(nDirection);
        const float fHalfArc = static_cast<float>(nSlices) / static_cast<float>(nAllSlices) * 64.0f * 0.5f;
        nMinDirection = static_cast<int>(fDirection - fHalfArc) % 64;
        nMaxDirection = static_cast<int>(fDirection + fHalfArc) % 64;
        if (nMinDirection < 0)
            nMinDirection += 64;
        if (nMaxDirection < 0)
            nMaxDirection += 64;
    }
    ArcAttack tArgs;
    tArgs.tOrigin = tCoord;
    tArgs.pOwner = pUnit;
    tArgs.pSkillsTxt = pSkillsTxt;
    tArgs.nSkillId = nSkillId;
    tArgs.nSkillLevel = nSkillLevel;
    tArgs.nMinDirection = nMinDirection;
    tArgs.nMaxDirection = nMaxDirection;
    tArgs.nDamagePct = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxt->nRangeCalc, nSkillId, nSkillLevel);
    const unsigned int dwFilter = pSkillsTxt->dwAuraFilter;
    tArgs.nField2C = pSkillsTxt->nSrcDam ? pSkillsTxt->nSrcDam : 128;
    const int nRange = sub_0000000140282B00(pUnit) + 4 + tArgs.nDamagePct;
    D2RoomPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = 0;
    tPosition.nY = 0;
    // the image stores neither of the last two arguments (the callee writes both slots before it reads them); what was
    // passed isn't known, 0 and 1 are what the solved callers of the same helper use
    sub_00000001403ACFE0(pGame, pUnit, tPosition, nRange, dwFilter, sub_0000000140457B80, &tArgs, 0, 0, 0);
    return 1;
}
