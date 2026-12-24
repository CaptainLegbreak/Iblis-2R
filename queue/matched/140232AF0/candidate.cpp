struct BitReader_1400E1060
{
    const void* pData;          // 0x00
    long long nBitCount;        // 0x08
    long long nBitPos;          // 0x10
    long long nCache;           // 0x18
    int nCacheBits;             // 0x20
};

struct ItemData_140232AF0
{
    unsigned char aUnk00[0x18];
    unsigned int dwFlags;            // 0x18
    unsigned char aUnk1C[0x1C];
    int nItemLevel;                  // 0x38
    unsigned char aUnk3C[6];
    unsigned short wRarePrefix;      // 0x42
    unsigned short wRareSuffix;      // 0x44
    unsigned char aUnk46[2];
    unsigned short aPrefixes[3];     // 0x48
    unsigned short aSuffixes[3];     // 0x4E
};

struct Unit
{
    int type;                        // 0x00
    int classId;                     // 0x04
    unsigned char aUnk08[8];
    ItemData_140232AF0* data;        // 0x10
};

unsigned int sub_000000014075C540(BitReader_1400E1060* pReader, int nBits);   // 0x000000014075C540
int sub_000000014022F610(Unit* pItem, BitReader_1400E1060* pReader, int bCheck, int nVersion);   // 0x000000014022F610
int sub_0000000140230250(Unit* pItem, BitReader_1400E1060* pReader, int bCheck, int bFlag, void* pUnknown, int nVersion);   // 0x0000000140230250

inline ItemData_140232AF0* GetItemData(Unit* pItem)
{
    ItemData_140232AF0* pData = nullptr;
    if (pItem && pItem->type == 4)
        pData = pItem->data;
    return pData;
}

inline bool IsItem(const Unit* pUnit)
{
    if (!pUnit)
        return false;
    return pUnit->type == 4;
}

inline void SetItemFlags(Unit* pItem, unsigned int dwFlags)
{
    if (IsItem(pItem) && pItem->data)
        pItem->data->dwFlags = dwFlags;
}

inline void SetItemFlag(Unit* pItem, unsigned int dwFlag, bool bSet)
{
    ItemData_140232AF0* pData = GetItemData(pItem);
    if (pData)
    {
        if (bSet)
            pData->dwFlags |= dwFlag;
        else
            pData->dwFlags &= ~dwFlag;
    }
}

inline void SetItemLevel(Unit* pItem, int nLevel)
{
    ItemData_140232AF0* pData = GetItemData(pItem);
    if (pData)
        pData->nItemLevel = nLevel >= 1 ? nLevel : 1;
}

inline void SetPrefix(Unit* pItem, int nIndex, unsigned short wId)
{
    if (pItem && pItem->type == 4 && pItem->data)
        pItem->data->aPrefixes[nIndex] = wId;
}

inline void SetSuffix(Unit* pItem, int nIndex, unsigned short wId)
{
    if (pItem && pItem->type == 4 && pItem->data)
        pItem->data->aSuffixes[nIndex] = wId;
}

inline void SetRarePrefix(Unit* pItem, unsigned short wId)
{
    if (IsItem(pItem) && pItem->data)
        pItem->data->wRarePrefix = wId;
}

inline void SetRareSuffix(Unit* pItem, unsigned short wId)
{
    if (pItem && pItem->type == 4 && pItem->data)
        pItem->data->wRareSuffix = wId;
}

inline int ReadSigned16(BitReader_1400E1060* pReader)
{
    int nValue = sub_000000014075C540(pReader, 16);
    if (nValue & 0x8000)
        nValue |= 0xFFFF0000;
    return nValue;
}

// Skips to the next whole byte and returns the number of bytes used (nBitPos counts bytes, nCache the bits of the next one).
inline unsigned long long AlignToByte(BitReader_1400E1060* pReader)
{
    if (pReader->nCache)
    {
        pReader->nCache = 0;
        ++pReader->nBitPos;
    }
    return pReader->nBitPos;
}

// Reads an item from its packed form and returns the number of bytes used. Old saves start each item with "JM".
// 0x0000000140232AF0
unsigned long long sub_0000000140232AF0(Unit* pItem, const void* pData, unsigned long long nSize, int bSave, void* pUnused, int nVersion,
                                  int* pError)
{
    BitReader_1400E1060 tReader;
    tReader.pData = pData;
    tReader.nBitCount = nSize * 8;
    tReader.nBitPos = 0;
    tReader.nCache = 0;
    tReader.nCacheBits = 0;
    if (bSave && (unsigned int)nVersion <= 0x60 && ReadSigned16(&tReader) != 0x4D4A)
    {
        *pError = 1;
        return 0;
    }
    *pError = 0;
    unsigned int dwFlags = sub_000000014075C540(&tReader, 32);
    const int dwOld = dwFlags & 0x2000000;
    if (dwOld)
        dwFlags &= ~0x2000000;
    int bOld = 0;
    if (dwOld)
        bOld = 1;
    SetItemFlags(pItem, 0);
    SetItemFlag(pItem, dwFlags, true);
    SetItemFlag(pItem, 0x80000, false);
    SetItemLevel(pItem, 1);
    for (int i = 0; i < 3; ++i)
    {
        SetPrefix(pItem, i, 0);
        SetSuffix(pItem, i, 0);
    }
    SetRarePrefix(pItem, 0);
    SetRareSuffix(pItem, 0);
    if (dwFlags & 0x200000)
    {
        if (sub_000000014022F610(pItem, &tReader, bSave, nVersion) <= 0)
            *pError = 1;
    }
    else if (sub_0000000140230250(pItem, &tReader, bSave, bOld, nullptr, nVersion) <= 0)
        *pError = 1;
    return AlignToByte(&tReader);
}
