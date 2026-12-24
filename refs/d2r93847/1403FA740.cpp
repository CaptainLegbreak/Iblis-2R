// 0x0000000140554C40  D2Game\src\Skills\SkillSor.cpp
// From Iblis-Codex's SKILLS_SrvDo027_Teleport (1.14d 0x005CA360); offsets from the D2R disassembly.

struct D2ActiveRoomStrc;
struct D2UnitStrc;

struct D2GameStrc
{
    char pad0x000[0x106];
    unsigned char nDataFlag;            // +0x106
};

struct D2LevelsTxt
{
    char pad0x00[0x0E];
    unsigned char nTeleport;            // +0x0E
};

int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
D2LevelsTxt* DATATBLS_GetLevelsTxtRecord(unsigned char nDataFlag, int nLevelId);   // 0x000000014032C4A0
int UNITS_TestCollisionByCoordinates(D2UnitStrc* pUnit, int nX, int nY, int nMask);   // 0x0000000140350A20
int SUNIT_TeleportUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int a6, int a7);   // 0x0000000140491CA0

// 0x0000000140554C40
int SKILLS_SrvDo027_Teleport(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    int nTargetX;
    int nTargetY;
    D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nTargetX, &nTargetY);

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
    {
        return 0;
    }

    D2LevelsTxt* pLevelsTxtRecord = DATATBLS_GetLevelsTxtRecord(pGame->nDataFlag, DUNGEON_GetLevelIdFromRoom(pRoom));
    if (pLevelsTxtRecord && pLevelsTxtRecord->nTeleport != 0 && (pLevelsTxtRecord->nTeleport != 2 || !UNITS_TestCollisionByCoordinates(pUnit, nTargetX, nTargetY, 0x804)))
    {
        return SUNIT_TeleportUnit(pGame, pUnit, 0, nTargetX, nTargetY, 0, 0);
    }

    return 0;
}
