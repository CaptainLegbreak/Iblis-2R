struct Entry_140971D00
{
    unsigned int nFirst;                    // 0x00
    char pad04[0x4];
    unsigned int nSecond;                   // 0x08
    unsigned int nThird;                    // 0x0C
};

struct Object_140971D00
{
    char pad00[0xF4];
    unsigned short nEntries;                // 0xF4
    char padF6[0x2];
    Entry_140971D00* pEntries;              // 0xF8
};

// 0x0000000140971D00
int sub_0000000140971D00(Object_140971D00* pThis, unsigned int nIndex, unsigned int* pFirst, unsigned int* pSecond, unsigned int* pThird)
{
    if (!pSecond || !pThird)
        return 6;
    unsigned int nValue = pThis->nEntries;
    if (pFirst)
    {
        if (nIndex >= nValue)
            return 0x8E;
        *pFirst = pThis->pEntries[nIndex].nFirst;
        *pSecond = pThis->pEntries[nIndex].nSecond;
        nValue = pThis->pEntries[nIndex].nThird;
    }
    *pThird = nValue;
    return 0;
}
