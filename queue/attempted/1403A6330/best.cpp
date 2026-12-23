// PLRSAVE2_ReadStats (Iblis-Codex 0x0056A620, Source/D2Game/PLAYER/PlrSave2.cpp): reads a save's stats section. Saves
// after version 94 have the packed form; older ones a bit per stat and then the values.
struct D2GameStrc
{
    char _unk0x000[0x102];
    unsigned char nLevel102;                // 0x102: 255 for any level
    unsigned char nLevelRange103;           // 0x103: how far from it a character may be; 255 for any
};

struct D2StatListExStrc;
struct D2ItemStatCostTxt;

struct D2UnitStrc
{
    char _unk0x000[0x88];
    D2StatListExStrc* pStatListEx;          // 0x88
    char _unk0x090[0x1BD - 0x90];
    unsigned char nDataSet;                 // 0x1BD
};

extern const int g_aBitCount_141754D10[256] =   // 0x0000000141754D10
{
    0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4, 1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
    1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5, 2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5, 2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6, 3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
    1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5, 2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6, 3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6, 3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
    3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7, 4, 5, 5, 6, 5, 6, 6, 7, 5, 6, 6, 7, 6, 7, 7, 8
};
extern const int g_dwBitMasks[32] = { 0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, (int)0x80000000u };   // 0x000000014165ABB0
int PLRSAVE2_ReadStatsEx(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char** ppSection, unsigned char* pEnd);   // 0x00000001403A6130
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
D2ItemStatCostTxt* SKILLS_GetItemStatCostTxtRecord(unsigned char nDataSet, int nStatId);   // 0x00000001400F94C0
int STATLIST_GetStatValueByKey(D2StatListExStrc* pStatList, int nKey, D2ItemStatCostTxt* pRecord);   // 0x0000000140250EA0

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2ItemStatCostTxt* pRecord = SKILLS_GetItemStatCostTxtRecord(pUnit->nDataSet, nStatId);
    if (!pRecord || !pUnit->pStatListEx)
        return 0;
    return STATLIST_GetStatValueByKey(pUnit->pStatListEx, (nStatId << 16) | nLayer, pRecord);
}

inline int BITMANIP_SumByteTable(const unsigned char* pBegin, const unsigned char* pEnd)
{
    int nSum = 0;
    for (const unsigned char* p = pBegin; p < pEnd; ++p)
        nSum += g_aBitCount_141754D10[*p];
    return nSum;
}

inline int Abs_1403A6330(int n) { return n < 0 ? -n : n; }

// 0x00000001403A6330
int PLRSAVE2_ReadStats(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char** ppSection, unsigned char* pEnd, unsigned int nVersion, int nStats)
{
    if (nVersion > 0x5E)
        return PLRSAVE2_ReadStatsEx(pGame, pUnit, ppSection, pEnd);

    const int nHeaderSectionLength = (nStats + 7) / 8;
    unsigned char* pData = *ppSection;
    if (pData + 2 + nHeaderSectionLength > pEnd)
        return 0x12;

    const unsigned short nHeader = *(unsigned short*)pData;
    pData += 2;
    if (nHeader != 0x6667)
        return 0x12;

    unsigned char* pHeaderData = pData;
    pData += nHeaderSectionLength;
    if ((unsigned char*)((int*)pData + BITMANIP_SumByteTable(pHeaderData, pData)) > pEnd)
        return 0x12;

    int nCounter = 0;
    for (int i = 0; i < nStats; ++i)
    {
        if (pHeaderData[i >> 3] & g_dwBitMasks[i & 7])
        {
            const int nValue = ((int*)pData)[nCounter];
            ++nCounter;
            STATLIST_SetUnitStat(pUnit, i, nValue, 0);
        }
        else
        {
            STATLIST_SetUnitStat(pUnit, i, 0, 0);
        }
    }

    *ppSection = (unsigned char*)((int*)pData + nCounter);
    if (pGame->nLevelRange103 != 0xFF && pGame->nLevel102 != 0xFF
        && Abs_1403A6330(STATLIST_UnitGetStatValue(pUnit, 12, 0) - pGame->nLevel102) > pGame->nLevelRange103)
        return 0x12;
    return 0;
}
