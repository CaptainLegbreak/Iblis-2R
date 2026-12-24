struct Array_140775090
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_0000000140775090(Array_140775090* pArray, unsigned int nCount);   // 0x0000000140775090
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Info_1408DC4B0
{
    unsigned long long nFirst;              // 0x00
    unsigned int nSecond;                   // 0x08
};

struct Source_1408DC4B0
{
    char aUnknown00[0x10];
    Info_1408DC4B0 tInfo;                   // 0x10
    unsigned char aUnknown20[4];
    unsigned char nFlags;                   // 0x24
    char aUnknown25[0x23];
    int nKind;                              // 0x48
    char aUnknown4C[4];
    unsigned char nMode;                    // 0x50
};

struct Item_1408DC4B0
{
    char aUnknown00[0x48];
    unsigned char bEnabled;                 // 0x48
    char aUnknown49[7];
};

struct ItemList_1408DC4B0
{
    Item_1408DC4B0* pData;
    unsigned int nSize;
};

struct Pick_1408DC4B0
{
    unsigned int nType;
    unsigned int nIndex;
};

struct Result_1408DC4B0
{
    unsigned int nFlags;                    // 0x00
    Info_1408DC4B0 tInfo;                   // 0x08
    Array_140775090 tPicks;                 // 0x18
    char aUnknown28[0x22];
    unsigned char bHasInfo;                 // 0x4A
};

// Appends one entry to the array, growing it by half again plus eight; returns the new entry's index.
inline unsigned int PushBack(Array_140775090* pArray)
{
    unsigned int nIndex = pArray->nSize;
    unsigned int nNewSize = nIndex + 1;
    if (nIndex >= pArray->nCapacity)
    {
        unsigned int nNewCapacity;
        if (nNewSize == 0)
            nNewCapacity = nNewSize + 8;
        else
        {
            nNewCapacity = nNewSize + 8 + (nNewSize >> 1);
            if (nNewCapacity < nNewSize)
                return g_0000000141C48F60;
        }
        if (!sub_0000000140775090(pArray, nNewCapacity))
            return g_0000000141C48F60;
    }
    pArray->nSize = nNewSize;
    return nIndex;
}

inline Pick_1408DC4B0& Back(Array_140775090* pArray)
{
    return ((Pick_1408DC4B0*)pArray->pData)[pArray->nSize - 1];
}

// Fills the result's flags and info from the source and lists the enabled items.
// 0x00000001408DC4B0
bool sub_00000001408DC4B0(Source_1408DC4B0* pSource, ItemList_1408DC4B0* pItems, Result_1408DC4B0* pResult, bool bForce)
{
    bool bAll = (pSource->nFlags & 1) || bForce;
    unsigned int nFlags = ((pSource->nMode & 1) << 11) + 0xC00;
    switch (pSource->nKind)
    {
    case 2:
    case 3:
    case 4:
        nFlags |= 0x4000;
        break;
    case 5:
        nFlags |= 0xE000;
        break;
    default:
        nFlags |= 0x2000;
        break;
    }
    bool bHasInfo = pResult->bHasInfo;
    if (bHasInfo)
    {
        Info_1408DC4B0 tInfo;
        tInfo.nFirst = pSource->tInfo.nFirst;
        tInfo.nSecond = pSource->tInfo.nSecond;
        pResult->nFlags = nFlags;
        pResult->tInfo = tInfo;
    }
    unsigned int nCount = pItems->nSize;
    bool bSkipped = false;
    if (nCount > pResult->tPicks.nCapacity && !sub_0000000140775090(&pResult->tPicks, nCount))
        return false;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        if (bAll && pItems->pData[i].bEnabled)
        {
            if (PushBack(&pResult->tPicks) == g_0000000141C48F60)
                return false;
            Back(&pResult->tPicks).nType = 1;
            Back(&pResult->tPicks).nIndex = i;
        }
        else
            bSkipped = true;
    }
    if (bSkipped && bHasInfo)
        pResult->nFlags |= 1;
    return true;
}
