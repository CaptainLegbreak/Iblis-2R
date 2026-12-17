// DUNGEON_GetLevelIdFromRoom. Body from Iblis-Codex (Source/D2Common/DUNGEON/Dungeon.cpp, 1.14d 0x0061A1B0)
// and D2MOO; x64 offset of pDrlgRoom taken from the disassembly.
struct D2DrlgRoomStrc;

struct D2ActiveRoomStrc
{
    void* pUnknown0x00;
    void* pUnknown0x08;
    void* pUnknown0x10;
    D2DrlgRoomStrc* pDrlgRoom;            // +0x18
};

int DRLGROOM_GetLevelId(D2DrlgRoomStrc* pDrlgRoom);   // 0x0000000140360FC0

// 0x00000001402EFC10
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
    {
        return 0;
    }

    return DRLGROOM_GetLevelId(pRoom->pDrlgRoom);
}
