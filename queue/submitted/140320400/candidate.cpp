#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2DrlgActStrc
{
    char unk0x00[0x70];
    void* pDrlg;                            // 0x70
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char unk0x004[0x20 - 0x04];
    char unk0x020[0x3C];                    // 0x020: this quest's own data
    unsigned char nUnk0x5C;                 // 0x05C
    char unk0x05D[0x310 - 0x5D];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x000
};
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nItemsTxtVersion;         // 0x0106
    char unk0x0107[0x190 - 0x107];
    D2DrlgActStrc** actII;                  // 0x0190
    char unk0x0198[0x21D8 - 0x198];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
// noalias (non-original) on these two, as in 0x00000001401F75B0: the link had their bodies.
__declspec(noalias) D2ActiveRoomStrc* sub_000000014029E150(unsigned char nVersion, void* pDrlg, int nLevelId, int nArg4, int* pTileX, int* pTileY);   // 0x000000014029E150
// iblis: differs its first argument is a data set number, a byte
__declspec(noalias) D2ActiveRoomStrc* COLLISION_GetFreeCoordinatesImpl(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, D2CoordStrc* pField, int nSize, unsigned int nMask, unsigned int nFieldMask, int nArg7, int nMaxDistance, int nArg9);   // 0x0000000140265040
// iblis: differs the same rooms and coordinates under the types this function uses
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* p, int x, int y);   // 0x0000000140255D60
void sub_00000001402C1E70(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom);   // 0x00000001402C1E70

__forceinline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId)
{
    D2QuestInfoStrc* pInfo = pGame->pQuestControl;
    if (!pInfo)
        return nullptr;
    for (D2QuestDataStrc* pQuest = pInfo->pLastQuest; pQuest; pQuest = pQuest->next)
        if (pQuest->id == nQuestId)
            return pQuest;
    return nullptr;
}
// The verified body of 0x00000001401F75B0, inlined here.
__forceinline D2ActiveRoomStrc* DUNGEON_FindPresetRoom(unsigned char nVersion, D2DrlgActStrc* pAct, int nLevelId, int nArg4, int* pX, int* pY, int nSize)
{
    D2_ASSERT(pAct);
    int nTileX = 0, nTileY = 0;
    D2ActiveRoomStrc* pRoom = sub_000000014029E150(nVersion, pAct->pDrlg, nLevelId, nArg4, &nTileX, &nTileY);
    if (!pRoom)
        return nullptr;
    D2CoordStrc tPoint = { 5 * nTileX + 3, 5 * nTileY + 3 };
    D2_ASSERT(COLLISION_GetFreeCoordinatesImpl(pRoom, &tPoint, nullptr, nSize, 0x1C09, 0x1C09, 0, 50, 1));
    *pX = tPoint.nX;
    *pY = tPoint.nY;
    return COLLISION_GetRoomBySubTileCoordinates(pRoom, *pX, *pY);
}
__forceinline bool QUESTS_FindPortalSpot(D2GameStrc* pGame, D2CoordStrc* pCoord, D2ActiveRoomStrc** ppRoom)
{
    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pGame, 13);
    if (pQuest && pQuest->nUnk0x5C == 1)
    {
        int nX;
        int nY;
        D2ActiveRoomStrc* pRoom = DUNGEON_FindPresetRoom(pGame->nItemsTxtVersion, pGame->actII[1], 40, 12, &nX, &nY, 3);
        if (pRoom)
            sub_00000001402C1E70(pGame, pRoom);
        if (!pRoom)
            return 0;
        pRoom = COLLISION_GetFreeCoordinatesImpl(pRoom, pCoord, nullptr, 3, 0xBE11, 0xBE11, 0, 50, 7);
        if (pRoom)
        {
            pCoord->nX = nX;
            pCoord->nY = nY;
            *ppRoom = pRoom;
            return 1;
        }
    }
    return 0;
}

// Finds where a quest's portal to level 73 stands: in front of the staff's place, once that quest has got so far.
// 0x0000000140320400
int sub_0000000140320400(D2GameStrc* pGame, D2CoordStrc* pCoord, int nLevelId, D2ActiveRoomStrc** ppRoom)
{
    if (nLevelId == 73)
        return QUESTS_FindPortalSpot(pGame, pCoord, ppRoom);
    return 0;
}
