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

void DRLGROOMTILE_LoadDT1FilesForRoom(unsigned char nAct, D2DrlgRoomStrc* pRoomEx);   // 0x00000001402B3C30
void sub_00000001402A18F0(unsigned char nAct, D2DrlgRoomStrc* pRoomEx);   // 0x00000001402A18F0
struct Room;
void DRLGACTIVATE_CreateRoom(unsigned char v,Room*r);   // 0x000000014027FA30

// Makes sure the room's tiles are loaded and set up, then returns the pointer at +0x58.
// 0x0000000140280090
void* sub_0000000140280090(unsigned char nAct, D2DrlgRoomStrc* pRoomEx)
{
    if (!(pRoomEx->dwFlags & 0x1000000))
        DRLGROOMTILE_LoadDT1FilesForRoom(nAct, pRoomEx);
    if (!(pRoomEx->dwFlags & 0x2000000) && pRoomEx->nRoomType == 2)
        sub_00000001402A18F0(nAct, pRoomEx);
    if (!(pRoomEx->dwFlags & 0x100000))
        DRLGACTIVATE_CreateRoom(nAct, (Room*)pRoomEx);
    return pRoomEx->p58;
}
