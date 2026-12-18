// Adapted from Iblis-Codex ACT5Q6_UnitIterate_CreateLastPortal (1.14d) and D2MOO's a5q6.cpp (MIT).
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

int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoords);   // 0x000000014034A040
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
D2UnitStrc* sub_0000000140490410(int nUnitType, int nClassId, int nX, int nY, D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, unsigned short nFlags, int nKind, int nArg8, void* pArg9);   // 0x0000000140490410
void QUESTS_GetFreePosition(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, unsigned int nSize, unsigned int fCollision, D2ActiveRoomStrc** ppRoom, int nId, int nRadius);   // 0x0000000140517F90

// 0x0000000140550110
int ACT5Q6_UnitIterate_CreateLastPortal(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom || DUNGEON_GetLevelIdFromRoom(pRoom) != 132)
    {
        return 0;
    }

    D2CoordStrc tCoord;
    UNITS_GetCoords(pUnit, &tCoord);
    tCoord.nX += 5;
    D2ActiveRoomStrc* pFreeRoom = UNITS_GetRoom(pUnit);
    QUESTS_GetFreePosition(pGame, pRoom, &tCoord, 5, 0x1C09, &pFreeRoom, 18, 100);
    if (pFreeRoom)
    {
        D2UnitStrc* pPortal = sub_0000000140490410(2, 565, tCoord.nX, tCoord.nY, pGame, pFreeRoom, 1, 1, 0, nullptr);
        if (pPortal)
        {
            const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pPortal, "D2Game\\src\\Quests\\a5q6.cpp", 132));
            EVENT_SetEvent(pGame, pPortal, 1, pGame->dwGameFrame + 1 + ((unsigned int)pObjectsTxtRecord->dwFrameCnt[1] >> 8), 0, 0, 0);
        }
    }

    return 1;
}
