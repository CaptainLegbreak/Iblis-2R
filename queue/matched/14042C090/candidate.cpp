// Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): runs the evil-monster step (0x140595750) and returns its result when it has one;
// otherwise, if the monster's spot is blocked for its collision pattern (0x140364C70, mask 0x40) and its class
// allows it (0x1401A2D30, kind 2), it walks a few steps (0x1404A8320, 5); else its AI event (2) is rescheduled
// twenty frames on.

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
struct D2FP32_16;
struct D2GameStrc;
struct D2UnitStrc;

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
    char unk0x107[0x69];
    int nGameFrame;                         // 0x170
};

struct D2FP32_16
{
    union
    {
        unsigned short wOffsetX;            // 0x00
        unsigned int dwPrecisionX;          // 0x00
        struct
        {
            char unk0x00_2[0x2];
            unsigned short wPosX;   // 0x02
        };
    };
    union
    {
        unsigned short wOffsetY;            // 0x04
        unsigned int dwPrecisionY;          // 0x04
        struct
        {
            char unk0x04_6[0x2];
            unsigned short wPosY;   // 0x06
        };
    };
};

struct D2DynamicPathStrc
{
    D2FP32_16 nCurrent;                  // 0x00
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2MonStats2Txt
{
    char unk0x00[0xF0];
    unsigned char nModeFlags;               // 0xF0
};

struct D2TimerStrc
{
    unsigned char nType;                    // 0x00
    char unk0x01[0x37];
    D2TimerStrc* pNext;                     // 0x38
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x30];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2UnitStaticPathStrc* pStaticPath;     // 0x38
    };
    char unk0x40[0x108];
    D2TimerStrc* pLinkedUnits;                   // 0x148
};

D2UnitStrc* sub_0000000140414D20(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pTargetArgs, int* pDistance, void* pSearchArgs, unsigned char nFlags);   // 0x0000000140414D20
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x000000014026CF30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_00000001402ABEC0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x00000001402ABEC0
const D2MonStats2Txt* sub_000000014006CB50(unsigned char nDataSet, int nClassId);   // 0x000000014006CB50
// iblis: differs the same object under the type this unit uses
void sub_000000014042CEE0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nSteps);   // 0x000000014042CEE0
// iblis: differs the same object under the type this unit uses
void sub_0000000140335020(D2GameStrc* pGame, D2TimerStrc* pTimer);   // 0x0000000140335020
// iblis: differs the same object under the type this unit uses
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x0000000140336780
// iblis: differs the same object under the type this unit uses

inline int PATH_GetYPosition(D2DynamicPathStrc* hPath)
{
    return hPath->nCurrent.wPosY;
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetYPosition(pUnit->pDynamicPath);
        return 0;
    }
}

inline int PATH_GetXPosition(D2DynamicPathStrc* hPath)
{
    return hPath->nCurrent.wPosX;
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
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

inline int MONSTATS2_TestModeFlag(unsigned char nDataSet, int nClassId)
{
    const D2MonStats2Txt* pRecord = sub_000000014006CB50(nDataSet, nClassId);
    if (!pRecord)
        return 0;
    return pRecord->nModeFlags & 4;
}

inline void EVENT_FreeEvents(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    D2TimerStrc* pTimer = pUnit->pLinkedUnits;
    while (pTimer)
    {
        D2TimerStrc* pNext = pTimer->pNext;
        if (pTimer->nType == nType)
            sub_0000000140335020(pGame, pTimer);
        pTimer = pNext;
    }
}

inline int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int)
{
    D2_ASSERT(pUnit);
    if (pUnit)
        return pUnit->dwClassId;
    return -1;
}

// 0x000000014042C090
void* sub_000000014042C090(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg3, void* pArg4, void* pArg5, unsigned char nArg6)
{
    if (void* pResult = ((void*)sub_0000000140414D20(pGame, pUnit, pArg3, (int*)pArg4, pArg5, nArg6)))
    {
        return pResult;
    }

    const int nPattern = PATH_GetUnitCollisionPattern(pUnit);
    const int nY = UNITS_GetYPosition(pUnit);
    const int nX = UNITS_GetXPosition(pUnit);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (sub_00000001402ABEC0(pRoom, nX, nY, nPattern, 0x40))
    {
        const int nClassId = UNITS_GetUnitClassId(pUnit, "", 0);
        if (MONSTATS2_TestModeFlag(pGame->nDataSet, nClassId))
        {
            sub_000000014042CEE0(pGame, pUnit, 5);
            return nullptr;
        }
    }

    EVENT_FreeEvents(pGame, pUnit, 2);
    EVENT_SetEvent(pGame, pUnit, 2, pGame->nGameFrame + 20, 0, 0, 0);
    return nullptr;
}
