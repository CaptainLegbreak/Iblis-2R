#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2ActiveRoomStrc;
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
    char unk0x08[0x18];
    D2ActiveRoomStrc* pRoom;                // 0x20
    char unk0x28[0x34];
    int nMode;                  // 0x5C
    char unk0x60[0x10];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    char unk0x08[0x8];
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
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x28];
    int cachedType;                        // 0x178
    int cachedKind;                     // 0x17C
    int width;                             // 0x180
    int height;                             // 0x184
    char unk0x188[0x35];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

inline unsigned char UNITS_GetItemsTxtVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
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

struct Record_1401B7560
{
    char unk0x00[0x84];
    int auraRange;                    // 0x84
};
struct Coord
{
    int x;                                 // 0x00
    int y;                                 // 0x04
};
struct Object_1401B5340;
__declspec(noalias) Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
__declspec(noalias) int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x0000000140226030
__declspec(noalias) int sub_0000000140237600(D2UnitStrc* pUnit);   // 0x0000000140237600
__declspec(noalias) int sub_00000001402376B0(D2UnitStrc* pUnit);   // 0x00000001402376B0
__declspec(noalias) D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int x, int y);   // 0x0000000140255D60
__declspec(noalias) int sub_0000000140264150(D2ActiveRoomStrc* pRoom, int x, int y, int nMode, int nMask);   // 0x0000000140264150
__declspec(noalias) int sub_00000001402641F0(D2ActiveRoomStrc* pRoom, unsigned short nFromX, unsigned short nFromY, unsigned short* pToX, unsigned short* pToY, int nPattern, unsigned int nMask);   // 0x00000001402641F0
__declspec(noalias) D2ActiveRoomStrc* FreeCoordinatesImpl(D2ActiveRoomStrc* pRoom, Coord* pCoord, Coord* pOut, int nSize, unsigned int nMask, unsigned int nMask2, int nAdjacent, int nTries, int nArg9);   // 0x0000000140265040
struct Point;
__declspec(noalias)int sub_0000000140265650(D2ActiveRoomStrc* pRoom, Point const* pFrom, Point const* pTo, unsigned int nMask);   // 0x0000000140265650
__declspec(noalias) int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
struct Unit_140281A90;
__declspec(noalias)int sub_0000000140281A90(Unit_140281A90* pUnit, int x, int y);   // 0x0000000140281A90

__forceinline D2ActiveRoomStrc* UNITS_GetPathRoom(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->pRoom;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->pRoom;
        return nullptr;
    }
}

inline int UNITS_GetUnitSizeX(D2UnitStrc* pUnit)
{
    if (pUnit->cachedType != pUnit->dwUnitType || pUnit->cachedKind != pUnit->dwClassId)
    {
        pUnit->cachedType = pUnit->dwUnitType;
        pUnit->cachedKind = pUnit->dwClassId;
        pUnit->width = sub_0000000140237600(pUnit);
        pUnit->height = sub_00000001402376B0(pUnit);
    }
    return pUnit->width;
}

__forceinline D2DynamicPathStrc* UNITS_GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline int COLLISION_CheckLine(D2ActiveRoomStrc* pRoom, const Coord& tFrom, Coord tTo, unsigned int nMask)
{
    return sub_0000000140265650(pRoom, reinterpret_cast<Point const*>(&tFrom), reinterpret_cast<Point const*>(&tTo), nMask);
}

inline bool COLLISION_CanWalk(D2UnitStrc* pUnit, D2DynamicPathStrc* pPath, int nFromX, int nFromY, int x, int y)
{
    unsigned short nToX = static_cast<unsigned short>(x);
    unsigned short nToY = static_cast<unsigned short>(y);
    const int nPattern = PATH_GetUnitCollisionPattern(pUnit);
    return sub_00000001402641F0(pPath->pRoom, nFromX, nFromY, &nToX, &nToY, nPattern, 0) != 0;
}

inline int D2_Clamp(int nValue, int nMin, int nMax)
{
    const int nResult = nValue > nMin ? nValue : nMin;
    return nResult < nMax ? nResult : nMax;
}

void UNITSND_PlayPlayerSpeech(int* pUnit, int nSpeech);   // 0x000000014011E210

// D2Client's twin of 0x1404277A0 (Iblis-Codex SKILLS_AdjustTargetPosition, 1.14d 0x004C80D0): the unit's own data
// version picks the tables, and a player who finds no point says so (speech 20).
// 0x000000014018DD60
int sub_000000014018DD60(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int* pX, int* pY)
{
    const unsigned char nVersion = UNITS_GetItemsTxtVersion(pUnit);
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(nVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    const int nUnitX = UNITS_GetXPosition(pUnit);
    const int nUnitY = UNITS_GetYPosition(pUnit);
    const int nRange = sub_000000014028D240(nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxt->auraRange, nSkillId, nSkillLevel);
    int nDistance = sub_0000000140281A90(reinterpret_cast<Unit_140281A90*>(pUnit), *pX, *pY);
    nDistance = nDistance > 1 ? nDistance : 1;
    if (nDistance > nRange)
    {
        const int nDeltaX = (*pX - nUnitX) * nRange;
        const int nDeltaY = (*pY - nUnitY) * nRange;
        *pX = nDeltaX / nDistance + nUnitX;
        *pY = nDeltaY / nDistance + nUnitY;
    }
    int x = *pX;
    int y = *pY;
    const int nSideX = D2_Clamp(y - nUnitY, -2, 2);
    const int nSideY = D2_Clamp(nUnitX - x, -2, 2);
    Coord tCoord = { x, y };
    int nTries = 3;
    do
    {
        D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetPathRoom(pUnit), x, y);
        pRoom = FreeCoordinatesImpl(pRoom, &tCoord, nullptr, UNITS_GetUnitSizeX(pUnit), 0x1C09, 0x1C09, 1, 50, 1);
        y = tCoord.y;
        x = tCoord.x;
        if (pRoom && !sub_0000000140264150(pRoom, x, y, UNITS_GetPath(pUnit)->nMode, 0x1C09) && !COLLISION_CheckLine(pRoom, Coord{ nUnitX, nUnitY }, tCoord, 0x804) && sub_0000000140281A90(reinterpret_cast<Unit_140281A90*>(pUnit), x, y) <= nRange && COLLISION_CanWalk(pUnit, UNITS_GetPath(pUnit), nUnitX, nUnitY, x, y))
        {
            *pX = x;
            *pY = y;
            return 1;
        }
        --nTries;
        if (nTries == 2)
        {
            x = *pX + nSideX;
            y = *pY + nSideY;
            tCoord.x = x;
            tCoord.y = y;
        }
        else if (nTries == 1)
        {
            x = *pX - nSideX;
            y = *pY - nSideY;
            tCoord.x = x;
            tCoord.y = y;
        }
    } while (nTries);
    if (pUnit->dwUnitType == 0)
        UNITSND_PlayPlayerSpeech((int*)pUnit, 20);
    return 0;
}
