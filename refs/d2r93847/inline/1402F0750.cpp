struct D2DrlgRoomStrc;

struct D2ActiveRoomStrc
{
    char _unk0x00[0x18];
    D2DrlgRoomStrc* pDrlgRoom;                       // +0x18
};

int DRLGROOM_GetLevelId(D2DrlgRoomStrc* pDrlgRoom);   // 0x0000000140360FC0
int sub_0000000140327850(int nLevelId);   // 0x0000000140327850

// 0x00000001402F0750
int sub_00000001402F0750(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
    {
        return 0;
    }

    return sub_0000000140327850(DRLGROOM_GetLevelId(pRoom->pDrlgRoom));
}
