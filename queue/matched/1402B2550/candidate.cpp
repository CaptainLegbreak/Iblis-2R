struct Room_1402B2550
{
    char unk0x00[0x60];
    int nSubtileX;                          // 0x60
    int nSubtileY;                          // 0x64
};

struct Info_1402B2550
{
    int nScreenX;                           // 0x00
    int nScreenY;                           // 0x04
    int nOffsetX;                           // 0x08
    int nOffsetY;                           // 0x0C
    char unk0x10[0x8];
    int n18;                                // 0x18
    char unk0x1C[0x4];
    void* p20;                              // 0x20
    int n28;                                // 0x28
    char unk0x2C[0xC];
    int n38;                                // 0x38
    unsigned char a3C[3];                   // 0x3C
};

int sub_00000001402B22B0(unsigned char nType, Room_1402B2550* pRoom, Info_1402B2550* pInfo, void* pArg, int nZero, int nX, int nY);   // 0x00000001402B22B0

// 0x00000001402B2550
int sub_00000001402B2550(unsigned char nType, Room_1402B2550* pRoom, Info_1402B2550* pInfo, int nX, int nY, void* pArg, void* pData)
{
    pInfo->p20 = pData;
    pInfo->n28 = 0;
    pInfo->n18 = 0;
    pInfo->n38 = 0;
    pInfo->a3C[1] = 0xFF;
    pInfo->a3C[2] = 0xFF;
    pInfo->a3C[0] = 0xFF;
    if (pRoom)
    {
        pInfo->nOffsetX = nX - pRoom->nSubtileX;
        pInfo->nOffsetY = nY - pRoom->nSubtileY;
        int nNextY = nY + 1;
        pInfo->nScreenX = 80 * (nX - nNextY);
        pInfo->nScreenY = (80 * (nNextY + nX) >> 1) + 40;
    }
    return sub_00000001402B22B0(nType, pRoom, pInfo, pArg, 0, nX, nY);
}
