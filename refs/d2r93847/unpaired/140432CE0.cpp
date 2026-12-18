// 0x0000000140432CE0  Source/D2Game/Skills/Skills.cpp
// Adapted from Iblis-Codex D2GAME_CreatePortalObject (1.14d, Source/D2Game/SKILLS/Skills.cpp) and D2MOO (MIT): opens
// a portal object at (or near) a position and its twin in the destination level, both in the same act.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2ObjectsTxt
{
    char _unk0x00[0x98];
    int dwFrameCnt[8];                               // +0x98
};

int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget);   // 0x0000000140491960
unsigned char sub_0000000143E2B5C8_Unknown(unsigned char nDataSet, int nLevelId);
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
D2ActiveRoomStrc* COLLISION_FindFreeSpotWithMaskPair(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, D2CoordStrc* pReturnCoord, int nSize, int nMask, int nMoveMask, int nStep);   // 0x00000001403632F0
// iblis: differs the third argument is a pointer here (lea r8, the same coordinates the second one names)
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
D2UnitStrc* sub_0000000140490410(int nUnitType, int nClassId, int nX, int nY, D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, unsigned short nFlags, int nKind, int nArg8, void* pArg9);   // 0x0000000140490410
// iblis: differs the created unit is returned and used here, and the sixth argument is the room it is created in
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
D2UnitStrc* sub_0000000140435DD0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPortal, int nDestLevel, int nSourceLevel);   // 0x0000000140435DD0
unsigned char UNITS_GetObjectData09(const D2UnitStrc* pUnit);   // 0x000000014034ADF0
void sub_000000014034EA30(D2UnitStrc* pUnit, unsigned char nFlags);   // 0x000000014034EA30
void DUNGEON_ToggleHasPortalFlag(D2ActiveRoomStrc* pRoom, int bReset);   // 0x00000001402F0530
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440

// 0x0000000140432CE0
int D2GAME_CreatePortalObject(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nDestLevel, D2UnitStrc** ppSourceUnit, int nObjectId, int bPerm, int nArg10)
{
#line 4142 "D2Game\\src\\Skills\\Skills.cpp"
    D2_ASSERT(pGame);
#line 4143 "D2Game\\src\\Skills\\Skills.cpp"
    D2_ASSERT(pRoom);
    if (ppSourceUnit)
    {
        *ppSourceUnit = nullptr;
    }

    if (!nArg10 && pUnit && DUNGEON_IsRoomInTown(pRoom))
    {
        if ((nDestLevel != 39 && (nDestLevel < 133 || nDestLevel > 137)) || nObjectId != 60)
        {
            SUNIT_AttachSound(pUnit, 25, pUnit);
            return 0;
        }
    }

    const unsigned char nAct = sub_0000000143E2B5C8_Unknown(pGame->nDataSet, nDestLevel);
    const int nSourceLevel = DUNGEON_GetLevelIdFromRoom(pRoom);
    if (nAct != sub_0000000143E2B5C8_Unknown(pGame->nDataSet, nSourceLevel))
    {
        return 0;
    }

    D2CoordStrc coords;
    coords.nX = nX;
    coords.nY = nY;
    if (!bPerm)
    {
        if (!COLLISION_FindFreeSpotWithMaskPair(pRoom, &coords, &coords, 3, 0x3E01, 0xC01, 0))
        {
            return 0;
        }
    }

    const int nTargetX = coords.nX;
    const int nTargetY = coords.nY;
    D2ActiveRoomStrc* pTargetRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nTargetX, nTargetY);
    if (!pTargetRoom)
    {
        return 0;
    }

    D2UnitStrc* pPortal = sub_0000000140490410(2, nObjectId, nTargetX, nTargetY, pGame, pTargetRoom, 1, 1, 0, nullptr);
    if (ppSourceUnit)
    {
        *ppSourceUnit = pPortal;
    }

    UNITS_ChangeAnimMode(pPortal, 1);
    const int nFrameCnt = DATATBLS_GetObjectsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pPortal, "D2Game\\src\\Skills\\Skills.cpp", 4206))->dwFrameCnt[1];
    EVENT_SetEvent(pGame, pPortal, 1, pGame->dwGameFrame + 1 + (static_cast<unsigned int>(nFrameCnt) >> 8), 0, 0, 0);
    D2UnitStrc* pLinkPortal = sub_0000000140435DD0(pGame, pUnit, pPortal, nDestLevel, nSourceLevel);
    if (!pLinkPortal)
    {
        return 0;
    }

    sub_000000014034EA30(pLinkPortal, UNITS_GetObjectData09(pLinkPortal) | 3);
    DUNGEON_ToggleHasPortalFlag(pTargetRoom, 0);
    DUNGEON_ToggleHasPortalFlag(UNITS_GetRoom(pLinkPortal), 0);
    return 1;
}
