// Steps a cursor through an array of 16-bit values; 0xFFFF once it runs off the end.
struct sub_0000000140B0E7F0Strc
{
    char pad0[0xC];
    int nIndex;
    int pad10;
    int nCount;
    unsigned short* pValues;
};

// 0x0000000140B0E7F0
unsigned short sub_0000000140B0E7F0(sub_0000000140B0E7F0Strc* p)
{
    int nIndex = p->nIndex;
    if (nIndex + 1 < p->nCount)
    {
        p->nIndex = nIndex + 1;
        return p->pValues[nIndex + 1];
    }

    p->nIndex = p->nCount;
    return 0xFFFF;
}
