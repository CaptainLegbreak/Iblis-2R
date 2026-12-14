struct Buffer_1410E3310;
bool sub_00000001410E3610(void* pStorage, unsigned int nCapacity); // 0x00000001410e3610
void sub_00000001410E3030(Buffer_1410E3310* pBuffer, int nStart, void* pFill); // 0x00000001410e3030
extern char g_0000000142091C90;

struct Buffer_1410E3310
{
    char aPad[0x20];
    unsigned int nSize;                     // 0x20
    char aPad24[0x4];
    char aStorage[0x8];                     // 0x28
    unsigned int nCapacity;                 // 0x30
    unsigned int nMax;                      // 0x34
};

static inline bool Reserve(Buffer_1410E3310* pBuffer, unsigned int nWanted)
{
    if (nWanted <= pBuffer->nCapacity)
    {
        pBuffer->nCapacity = nWanted;
        return true;
    }
    unsigned int nNew;
    if (pBuffer->nMax == 0)
        nNew = nWanted;
    else
    {
        if (nWanted <= pBuffer->nMax)
        {
            pBuffer->nCapacity = nWanted;
            return true;
        }
        if (nWanted == 0)
            nNew = nWanted + 8;
        else
        {
            nNew = nWanted + 8 + (nWanted >> 1);
            if (nNew < nWanted)
                return false;
        }
    }
    void* pStorage = pBuffer->aStorage;
    if (!sub_00000001410E3610(pStorage, nNew))
        return false;
    pBuffer->nCapacity = nWanted;
    return true;
}

// 0x00000001410E3310
void sub_00000001410E3310(Buffer_1410E3310* pBuffer)
{
    Reserve(pBuffer, pBuffer->nSize);
    if (pBuffer->nCapacity != 0)
        sub_00000001410E3030(pBuffer, 0, &g_0000000142091C90);
}
