// Dungeon.cpp: the room's level id (0 without a room), passed on to 0x140079100. Written from the disassembly.

struct D2DrlgRoomStrc;

struct D2ActiveRoomStrc
{
    char _unk0x00[0x18];
    D2DrlgRoomStrc* pDrlgRoom;                       // +0x18
};

int DRLGROOM_GetLevelId(D2DrlgRoomStrc* pDrlgRoom);   // 0x0000000140360FC0
int sub_0000000140079100(int nLevelId);   // 0x0000000140079100

// 0x00000001402F06F0
int sub_00000001402F06F0(D2ActiveRoomStrc* pRoom)
{
    const int nLevelId = !pRoom ? 0 : DRLGROOM_GetLevelId(pRoom->pDrlgRoom);
    return sub_0000000140079100(nLevelId);
}
