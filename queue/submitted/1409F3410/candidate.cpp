struct Unk1409F3410Buffer
{
    char unk0x00[0x08];
    unsigned int nCapacity;                 // 0x08
    char unk0x0C[0x1A - 0x0C];
    short nOffset;                          // 0x1A
    char unk0x1C[0x62 - 0x1C];
    short nUsed;                            // 0x62
};

struct Unk1409F3410
{
    char unk0x00[0x18];
    Unk1409F3410Buffer* pBuffer;            // 0x18
};

int sub_00000001409D5B90(Unk1409F3410Buffer* pBuffer, int nCount, int nFlags);   // 0x00000001409D5B90

// 0x00000001409F3410
int sub_00000001409F3410(Unk1409F3410* pThis, int nCount)
{
    if (nCount)
    {
        Unk1409F3410Buffer* pBuffer = pThis->pBuffer;
        if ((unsigned int)(pBuffer->nUsed + nCount + pBuffer->nOffset) > pBuffer->nCapacity)
            return sub_00000001409D5B90(pBuffer, nCount, 0);
    }
    return 0;
}
