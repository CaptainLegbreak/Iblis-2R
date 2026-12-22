// Inferred opaque37A5F0 SUNIT_TeleportUnit mapping: verified-source caller passes exact game/unit/nullroom/x/y/0/0 flow. No callee body modeled.
// 0x0000000140445D50  D2Game\src\Skills\SkillSor.cpp
// From Iblis-Codex's SKILLS_SrvDo027_Teleport (1.14d 0x005CA360); offsets from the D2R disassembly.

struct D2ActiveRoomStrc;
struct D2UnitStrc;

struct Game
{
    char pad0x000[0x106];
    unsigned char nDataFlag;            // +0x106
};

struct Record14029FB60
{
    char pad0x00[0x14];
    unsigned char nTeleport;            // +0x0E
};

int D2GAME_GetXAndYFromTargetUnit(Game* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
// The level id (+0x1F8 of the level) of the room's level (+0x90). Names from D2MOO.

struct D2DrlgLevelStrc
{
    char _unk0x000[0x1F8];
    int nLevelId;                                    // +0x1F8
};

struct D2DrlgRoomStrc
{
    char _unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                    // +0x90
};

inline int DRLGROOM_GetLevelId(D2DrlgRoomStrc* data)
{
    return data->pLevel->nLevelId;
}

// DUNGEON_GetLevelIdFromRoom. Body from Iblis-Codex (Source/D2Common/DUNGEON/Dungeon.cpp, 1.14d 0x0061A1B0)
// and D2MOO; x64 offset of data taken from the disassembly.
struct D2DrlgRoomStrc;

struct D2ActiveRoomStrc
{
    void* pUnknown0x00;
    void* pUnknown0x08;
    void* pUnknown0x10;
    D2DrlgRoomStrc* data;            // +0x18
};



inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
    {
        return 0;
    }

    return DRLGROOM_GetLevelId(pRoom->data);
}

Record14029FB60* sub_000000014029FB60(unsigned char nDataFlag, int nLevelId);   // 0x000000014029FB60
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) int sub_0000000140282D80(D2UnitStrc* pUnit, int nX, int nY, int nMask);   // 0x0000000140282D80
int Teleport(Game* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int a6, int a7);   // 0x000000014037A5F0
// iblis: differs the same object under the type this unit uses

// 0x0000000140445D50
int SKILLS_SrvDo027_Teleport(Game* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    int nTargetY;
    int nTargetX;
    D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nTargetX, &nTargetY);

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
    {
        return 0;
    }

    Record14029FB60* pLevelsTxtRecord = sub_000000014029FB60(pGame->nDataFlag, DUNGEON_GetLevelIdFromRoom(pRoom));
    if (!pLevelsTxtRecord || !pLevelsTxtRecord->nTeleport) return 0;
    // Non-original value snapshot of the completed target coordinate output.
    const int y = nTargetY;
    if (pLevelsTxtRecord->nTeleport != 2 || !sub_0000000140282D80(pUnit, nTargetX, y, 0x804))
    {
        return Teleport(pGame, pUnit, 0, nTargetX, y, 0, 0);
    }

    return 0;
}
