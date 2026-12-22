struct D2DrlgRoomStrc
{
    char _unk0x00[0x50];
    unsigned int dwFlags;                   // 0x50
    char _unk0x54[0x4];
    void* p58;                              // 0x58
    char _unk0x60[0x10];
    unsigned char nType;                    // 0x70
    char _unk0x71[0x3];
    int nRoomType;                          // 0x74
};

void DRLGROOMTILE_LoadDT1FilesForRoom(unsigned char nAct, D2DrlgRoomStrc* pRoomEx);   // 0x00000001402FBA60
void sub_00000001402E9700(unsigned char nAct, D2DrlgRoomStrc* pRoomEx);   // 0x00000001402E9700
void DRLGACTIVATE_CreateRoom(unsigned char nAct, D2DrlgRoomStrc* pRoomEx);   // 0x00000001402C8F10

// Makes sure the room's tiles are loaded and set up, then returns the pointer at +0x58.
// 0x00000001402C9570
void* sub_00000001402C9570(unsigned char nAct, D2DrlgRoomStrc* pRoomEx)
{
    if (!(pRoomEx->dwFlags & 0x1000000))
        DRLGROOMTILE_LoadDT1FilesForRoom(nAct, pRoomEx);
    if (!(pRoomEx->dwFlags & 0x2000000) && pRoomEx->nRoomType == 2)
        sub_00000001402E9700(nAct, pRoomEx);
    if (!(pRoomEx->dwFlags & 0x100000))
        DRLGACTIVATE_CreateRoom(nAct, pRoomEx);
    return pRoomEx->p58;
}
