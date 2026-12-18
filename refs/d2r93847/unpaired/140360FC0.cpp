// The level id (+0x1F8 of the level) of the room's level (+0x90). Names from D2MOO.

struct D2DrlgLevelStrc
{
    char _unk0x000[0x1F8];
    int nLevelId;                                    // +0x1F8
};

struct D2DrlgRoomStrc
{
    char _unk0x00[0x90];
    D2DrlgLevelStrc* ptDrlgLevel;                    // +0x90
};

// 0x0000000140360FC0
int DRLGROOM_GetLevelId(D2DrlgRoomStrc* pDrlgRoom)
{
    return pDrlgRoom->ptDrlgLevel->nLevelId;
}
