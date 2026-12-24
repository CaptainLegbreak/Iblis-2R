struct Unk1409F3410Buffer
{
    char unk0x00[0x08];
    unsigned int nCapacity;                 // 0x08
    char unk0x0C[0x1A - 0x0C];
    short nOffset;                          // 0x1A
    char unk0x1C[0x62 - 0x1C];
    short nUsed;                            // 0x62
};

struct Unk140980800
{
    char unk0x00[0x18];
    Unk1409F3410Buffer* pBuffer;            // 0x18
};

int sub_0000000140962F80(Unk1409F3410Buffer* pBuffer, int nCount, int nFlags);   // 0x0000000140962F80

// 0x0000000140980800
int sub_0000000140980800(Unk140980800* pThis, int nCount)
{
    if (nCount)
    {
        Unk1409F3410Buffer* pBuffer = pThis->pBuffer;
        if ((unsigned int)(pBuffer->nUsed + nCount + pBuffer->nOffset) > pBuffer->nCapacity)
            return sub_0000000140962F80(pBuffer, nCount, 0);
    }
    return 0;
}
