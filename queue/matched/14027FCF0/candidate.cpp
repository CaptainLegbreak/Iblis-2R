struct D2DrlgRoomStrc
{
    char unk0x00[0x50];
    unsigned int dwFlags;                   // 0x50
    char unk0x54[0x70 - 0x54];
    unsigned char nType;                    // 0x70
    char unk0x71[0x74 - 0x71];
    int nRoomType;                          // 0x74
};

void DRLGROOMTILE_LoadDT1FilesForRoom(unsigned char nAct, D2DrlgRoomStrc* pRoomEx);   // 0x00000001402B3C30
void sub_00000001402A18F0(unsigned char nAct, D2DrlgRoomStrc* pRoomEx);   // 0x00000001402A18F0
void sub_000000014027FAF0(void* pValue, unsigned char nFlags);   // 0x000000014027FAF0
// iblis: differs the flag is passed in dl here (a byte), where other units pass an int

// 0x000000014027FCF0
void sub_000000014027FCF0(unsigned char nAct, D2DrlgRoomStrc* pRoomEx)
{
    if (!(pRoomEx->dwFlags & 0x1000000))
        DRLGROOMTILE_LoadDT1FilesForRoom(nAct, pRoomEx);
    if (pRoomEx->nRoomType == 2 && !(pRoomEx->dwFlags & 0x2000000))
        sub_00000001402A18F0(nAct, pRoomEx);
    if (pRoomEx->nType > 3)
        sub_000000014027FAF0(pRoomEx, 3);
}
