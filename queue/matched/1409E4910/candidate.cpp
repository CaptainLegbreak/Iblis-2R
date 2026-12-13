struct Entry_1409E4910
{
    unsigned int nFirst;                    // 0x00
    char pad04[0x4];
    unsigned int nSecond;                   // 0x08
    unsigned int nThird;                    // 0x0C
};

struct Object_1409E4910
{
    char pad00[0xF4];
    unsigned short nEntries;                // 0xF4
    char padF6[0x2];
    Entry_1409E4910* pEntries;              // 0xF8
};

// 0x00000001409E4910
int sub_00000001409E4910(Object_1409E4910* pThis, unsigned int nIndex, unsigned int* pFirst, unsigned int* pSecond, unsigned int* pThird)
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
