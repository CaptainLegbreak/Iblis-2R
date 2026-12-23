// Iblis-Codex's DRLGTILESUB_ApplySubstitutionBorder (1.14d 0x00670750, Source/D2Common/DRLG/TileSub.cpp), D2R form,
// with DRLGTILESUB_ApplySecondaryGroups inlined.
#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;              // 0x00
    unsigned int nHighSeed;             // 0x04
};

struct D2DrlgLevelStrc
{
    char unk0x000[0x1E4];
    D2SeedStrc pSeed;                   // 0x1E4
};

struct D2UnkOutdoorStrc
{
    D2DrlgLevelStrc* pLevel;            // 0x00
    int* field_8;                       // 0x08
    char unk0x10[0x14];
    int field_24;                       // 0x24
    int nLvlSubId;                      // 0x28
};

struct D2DrlgSubstGroupStrc
{
    char unk0x00[0x18];
};

struct D2DrlgFileStrc
{
    char unk0x00[0x88];
    int nSubstGroups;                   // 0x88
    char unk0x8C[4];
    D2DrlgSubstGroupStrc* pSubstGroups; // 0x90
};

struct D2LvlSubTxt
{
    int dwType;                         // 0x00
    char unk0x04[0x40];
    unsigned int dwBordType;            // 0x44
    char unk0x48[0x158 - 0x48];
    D2DrlgFileStrc* pDrlgFile;          // 0x158
    char unk0x160[0x2F0 - 0x160];
};

struct D2DataTables
{
    char unk0x0000[0x1910];
    D2LvlSubTxt* pLvlSub;               // 0x1910
    long long nLvlSubCount;             // 0x1918
    char unk0x1920[8];
    long long* pLvlSubIndex;            // 0x1928
};

struct D2DataTablesSlotStrc
{
    D2DataTables* tables;
    void* other;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Record2FFB60;
void sub_00000001402FFC60(unsigned char nVersion, Record2FFB60* pLvlSubTxtRecord);   // 0x00000001402FFC60
bool DRLGTILESUB_ApplySubstGroup(unsigned char nVersion, D2UnkOutdoorStrc* pOutdoor, D2LvlSubTxt* pLvlSubTxtRecord, D2DrlgSubstGroupStrc* pSubstGroup);   // 0x00000001402FE690

inline D2DataTables* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].tables;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned __int64 lSeed = pSeed->nHighSeed + 0x6AC690C5i64 * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

inline void DRLGTILESUB_ApplySecondaryGroups(unsigned char nVersion, D2UnkOutdoorStrc* pOutdoor, D2LvlSubTxt* pRecord)
{
    D2DrlgFileStrc* pFile = pRecord->pDrlgFile;
    D2DrlgLevelStrc* pLevel = pOutdoor->pLevel;
    const int nGroups = pFile->nSubstGroups;
    int nStart = 0;
    if (nGroups)
    {
        if (pOutdoor->field_24 == -1)
            pOutdoor->field_24 = 62;
        if (!pRecord->dwBordType)
            nStart = SEED_RollLimitedRandomNumber(&pLevel->pSeed, nGroups);
        for (int i = 0; i < nGroups; ++i)
        {
            if (DRLGTILESUB_ApplySubstGroup(nVersion, pOutdoor, pRecord, &pFile->pSubstGroups[(nStart + i) % nGroups])
                && !pRecord->dwBordType)
                break;
        }
    }
}

inline D2LvlSubTxt* DATATBLS_GetLvlSubTxtRecord(unsigned char nVersion, int nLvlSubId)
{
    D2DataTables* pTables = DATATBLS_GetDataTables(nVersion);
    D2_ASSERT(nLvlSubId >= 0);
    return &pTables->pLvlSub[pTables->pLvlSubIndex[nLvlSubId]];
}

inline D2LvlSubTxt* DATATBLS_GetLvlSubTxtEnd(unsigned char nVersion)
{
    D2DataTables* pTables = DATATBLS_GetDataTables(nVersion);
    return &pTables->pLvlSub[pTables->nLvlSubCount];
}

// 0x00000001402FE970
void DRLGTILESUB_ApplySubstitutionBorder(unsigned char nVersion, D2UnkOutdoorStrc* pOutdoor)
{
    // non-original: the sub type is held in a one-member struct and an empty loop follows, so that it is read
    // before the version check, as the image does
    struct SubType { int nId; } tSubType;
    tSubType.nId = pOutdoor->nLvlSubId;
    for (int nOnce = 1; nOnce; --nOnce) {}
    D2LvlSubTxt* pRecord = DATATBLS_GetLvlSubTxtRecord(nVersion, tSubType.nId);
    while (pRecord != DATATBLS_GetLvlSubTxtEnd(nVersion) && pRecord->dwType == tSubType.nId)
    {
        sub_00000001402FFC60(nVersion, (Record2FFB60*)pRecord);
        DRLGTILESUB_ApplySecondaryGroups(nVersion, pOutdoor, pRecord);
        ++pRecord;
    }
}
