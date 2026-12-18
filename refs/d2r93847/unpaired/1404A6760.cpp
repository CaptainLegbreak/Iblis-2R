// 0x00000001404A6760  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): runs the evil-monster step (0x140595750) and returns its result when it has one;
// otherwise, if the monster's spot is blocked for its collision pattern (0x140364C70, mask 0x40) and its class
// allows it (0x1401A2D30, kind 2), it walks a few steps (0x1404A8320, 5); else its AI event (2) is rescheduled
// twenty frames on.
struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int nGameFrame;                                  // +0x170
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

#include "D2Assert.h"

void* sub_0000000140595750(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg3, void* pArg4, void* pArg5, unsigned char nArg6);   // 0x0000000140595750
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x0000000140341870
// iblis: differs (unit) -> pattern: this caller passes the unit and keeps the result
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int sub_0000000140364C70(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x0000000140364C70
// iblis: differs (room, x, y, pattern, mask): this caller passes all five and tests the result
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
int sub_00000001401A2D30(unsigned char nDataSet, int nClassId, int nKind);   // 0x00000001401A2D30
// iblis: differs (data set, class id, kind): this caller passes all three and tests the result
void sub_00000001404A8320(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nSteps);   // 0x00000001404A8320
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, int nSkill); // 0x000000014048B890
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x00000001404A6760
void* sub_00000001404A6760(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg3, void* pArg4, void* pArg5, unsigned char nArg6)
{
    if (void* pResult = sub_0000000140595750(pGame, pUnit, pArg3, pArg4, pArg5, nArg6))
    {
        return pResult;
    }

    const int nPattern = PATH_GetUnitCollisionPattern(pUnit);
    const int nY = UNITS_GetYPosition(pUnit);
    const int nX = UNITS_GetXPosition(pUnit);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (sub_0000000140364C70(pRoom, nX, nY, nPattern, 0x40))
    {
#line 106 "D2Game\\src\\Ai\\AiTactics.cpp"
        const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
        if (sub_00000001401A2D30(pGame->nDataSet, nClassId, 2))
        {
            sub_00000001404A8320(pGame, pUnit, 5);
            return nullptr;
        }
    }

    EVENT_DeleteEvent(pGame, pUnit, 2, 0);
    EVENT_SetEvent(pGame, pUnit, 2, pGame->nGameFrame + 20, 0, 0, 0);
    return nullptr;
}
