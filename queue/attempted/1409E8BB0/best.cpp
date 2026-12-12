struct Source_9E8BB0
{
    unsigned char pad0[6];
    unsigned char b6;
    unsigned char b7;
};

struct Reader_9E8BB0
{
    char pad0[0x18];
    Source_9E8BB0* pSource;
    char pad20[8];
    int nIndex;
    int nCount;
    unsigned int nValue : 31;
    unsigned int bFlag : 1;
};

// 0x00000001409E8BB0
int sub_00000001409E8BB0(Reader_9E8BB0* pReader, Source_9E8BB0* pSource)
{
    pReader->pSource = pSource;
    pReader->nIndex = -1;
    pReader->bFlag = 0;
    pReader->nValue = (pSource->b6 << 7) | (pSource->b7 >> 1);
    pReader->nCount = 0;
    return 0;
}
