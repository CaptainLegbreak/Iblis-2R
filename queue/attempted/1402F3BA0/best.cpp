#include "D2Assert.h"

// Stamps a level preset's footprint into a level's tile grids: for every cell of the preset (LvlPrest SizeX/SizeY in
// tiles of 8) the flag grid gets bits 0x000F0000 cleared and (file << 16) | 0x200 set (plus bit 0 for presets 4-15
// and 364-375 when bMark is set), and the second grid's cell is zeroed; the preset id goes into the origin cell.
// A file of -1 means "the next file of this preset": the level keeps one pick entry per preset, created with a
// seeded random start, and each use advances it modulo the preset's file count.

struct LvlPrestTxt_1402F3BA0
{
    int nDef;                               // 0x00
    char pad04[0x24 - 0x04];
    int nSizeX;                             // 0x24
    int nSizeY;                             // 0x28
    char pad2C[0x3C - 0x2C];
    int nFiles;                             // 0x3C
    char pad40[0x1AC - 0x40];
};

struct D2DataTablesStrc
{
    char unk0x00[0x14D8];
    LvlPrestTxt_1402F3BA0* pLvlPrestTxt;    // 0x14D8
    unsigned long long nLvlPrestTxtRecordCount; // 0x14E0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

__forceinline LvlPrestTxt_1402F3BA0* DATATBLS_GetLvlPrestTxtRecord(unsigned char nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_0000000141E14C40[nVersion].pDataTables;
    if (nId >= 0 && (unsigned long long)nId < pDataTables->nLvlPrestTxtRecordCount)
        return &pDataTables->pLvlPrestTxt[nId];
    return nullptr;
}

struct Seed_1402F3BA0
{
    unsigned int nLowSeed;      // 0x00
    unsigned int nHighSeed;     // 0x04
};

inline unsigned int SEED_RollRandomNumber(Seed_1402F3BA0* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

inline int SEED_RollLimitedRandomNumber(Seed_1402F3BA0* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

void sub_00000001407D0100();   // 0x00000001407D0100
extern char g_0000000141D0B100[];   // 0x0000000141D0B100

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};

struct PresetFilePick_1402F3BA0
{
    int nLvlPrestId;                        // 0x00
    int nFiles;                             // 0x04
    int nPick;                              // 0x08
    PresetFilePick_1402F3BA0* pNext;        // 0x10

    static void* operator new(unsigned long long nSize)
    {
        sub_00000001407D0100();
        return reinterpret_cast<IAllocator*>(g_0000000141D0B100)->Allocate(nSize, 16);
    }
};

struct TileGrids_1402F3BA0
{
    char pad00[0x20];
    unsigned long long* pCells;             // 0x20
    int* pRowOffsets;                       // 0x28
    char pad30[0x70 - 0x30];
    unsigned long long* pFlags;             // 0x70
    int* pFlagRowOffsets;                   // 0x78
};

struct Level_1402F3BA0
{
    char pad000[0x18];
    TileGrids_1402F3BA0* pGrids;            // 0x18
    char pad020[0x1E4 - 0x20];
    Seed_1402F3BA0 tSeed;                   // 0x1E4
    PresetFilePick_1402F3BA0* pFilePicks;   // 0x1F0
};

void sub_0000000140301530(char* pThis, long long nValue);   // 0x0000000140301530
void sub_0000000140301540(unsigned __int64* pValue, unsigned __int64 nMask);   // 0x0000000140301540
void sub_0000000140301580(unsigned __int64* pValue, unsigned __int64 nMask);   // 0x0000000140301580

// 0x00000001402F3BA0
void sub_00000001402F3BA0(unsigned char nVersion, Level_1402F3BA0* pLevel, int nX, int nY, int nLvlPrestId, int nFile, bool bMark)
{
    TileGrids_1402F3BA0* pGrids = pLevel->pGrids;
    int nWidth = DATATBLS_GetLvlPrestTxtRecord(nVersion, nLvlPrestId)->nSizeX / 8;
    int nHeight = DATATBLS_GetLvlPrestTxtRecord(nVersion, nLvlPrestId)->nSizeY / 8;

    if (nFile == -1)
    {
        PresetFilePick_1402F3BA0* pPick = pLevel->pFilePicks;
        while (pPick && pPick->nLvlPrestId != nLvlPrestId)
            pPick = pPick->pNext;

        if (!pPick)
        {
            LvlPrestTxt_1402F3BA0* pLvlPrestTxtRecord = DATATBLS_GetLvlPrestTxtRecord(nVersion, nLvlPrestId);
            pPick = new PresetFilePick_1402F3BA0();
            pPick->nLvlPrestId = pLvlPrestTxtRecord->nDef;
            pPick->nFiles = pLvlPrestTxtRecord->nFiles;
            pPick->nPick = SEED_RollLimitedRandomNumber(&pLevel->tSeed, pLvlPrestTxtRecord->nFiles);
            pPick->pNext = pLevel->pFilePicks;
            pLevel->pFilePicks = pPick;
        }

        pPick->nPick = (pPick->nPick + 1) % pPick->nFiles;
        nFile = pPick->nPick;
    }

    for (int y = nY; y < nY + nHeight; ++y)
    {
        for (int x = nX; x < nX + nWidth; ++x)
        {
            sub_0000000140301580(&pGrids->pFlags[pGrids->pFlagRowOffsets[y] + x], 0xF0000);
            sub_0000000140301540(&pGrids->pFlags[pGrids->pFlagRowOffsets[y] + x], (nFile << 16) | 0x200);
            if (bMark && ((nLvlPrestId >= 4 && nLvlPrestId <= 15) || (nLvlPrestId >= 364 && nLvlPrestId <= 375)))
                sub_0000000140301540(&pGrids->pFlags[pGrids->pFlagRowOffsets[y] + x], 1);
            sub_0000000140301530(reinterpret_cast<char*>(&pGrids->pCells[pGrids->pRowOffsets[y] + x]), 0);
        }
    }

    sub_0000000140301530(reinterpret_cast<char*>(&pGrids->pCells[pGrids->pRowOffsets[nY] + nX]), nLvlPrestId);
}
