#include "D2Assert.h"
// FullprimaryOutDesr324 Act2Outdoor andcompleteinlinedhelpers PlaceVariants/TownTransition/Borders/3variantlists. WholeOutdoorGenerate Act2 branch independentlyproves2actualinputs.
using U32 = unsigned;
using U64 = unsigned long long;
struct Seed
{
    U32 low, high;
};
struct Level;
struct Coord
{
    int x, y, w, h;
};
struct Orth
{
    Level* pLevel;
    int nDirection, bPreset, bInit;
    Coord* pBox;
    Orth* pNext;
};
struct Outdoor
{
    char p[0xB0];
    int nGridWidth, nGridHeight;
    char q[0x280];
    Orth* pRoomData;
};
struct Level
{
    char p[0x18];
    Outdoor* pOutdoors;
    char q[0x1C4];
    Seed pSeed;
    char r[0xC];
    int eLevelId;
};
struct Record
{
    char p[0x3C];
    int dwFiles;
    char q[0x16C];
};
struct D2DataTablesStrc
{
    char p[0x14D8];
    Record* records;
    U64 count;
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
__forceinline Record* GetRecord(unsigned char v, int id)
{
    D2_ASSERT(v >= 1 && v <= 3);
    if (id >= 0)
    {
        auto* t = g_aDataTables[v].pDataTables;
        if (U64(id) < t->count)
            return &t->records[id];
    }
    return nullptr;
}
int sub_00000001402F41E0(unsigned char, Level*, int, int, int); // 0x00000001402F41E0
// iblis: differs actualwholebackend/currentcaller5slotSpawnPreset fixesflags15internally; datasetbytevsoldervoid*physicalview, allfiveinputs retained.
inline U32 SEED_RollRandomNumber_Inline(Seed* s)
{
    U64 n = s->high + 0x6AC690C5ull * s->low;
    s->high = U32(n >> 32);
    s->low = U32(n);
    return U32(n);
}
inline U32 SEED_RollLimitedRandomNumber_Inline(Seed* s, int max)
{
    if (max <= 0)
        return 0;
    if ((max - 1) & max)
        return SEED_RollRandomNumber_Inline(s) % max;
    return SEED_RollRandomNumber_Inline(s) & (max - 1);
}
__forceinline void DRLGOUTDESR_PlacePresetVariants(const int* pLevelPrestIds, int nVariants, int bIterateFiles, unsigned char version, Level* pLevel)
{
    auto v2_r = nVariants; auto& v2_ = v2_r;
    int nRand = SEED_RollLimitedRandomNumber_Inline(&pLevel->pSeed, v2_);
    GetRecord(version, pLevelPrestIds[nRand]);

    for (int i = 0; i < v2_; ++i)
    {
        if (bIterateFiles)
        {
            const int nFiles = GetRecord(version, pLevelPrestIds[nRand])->dwFiles;
            for (int nFile = 0; nFile < nFiles; ++nFile)
            {
                sub_00000001402F41E0(version, pLevel, pLevelPrestIds[nRand], nFile, 0);
            }
        }
        else
        {
            sub_00000001402F41E0(version, pLevel, pLevelPrestIds[nRand], -1, 0);
        }

        ++nRand;
        nRand -= nRand / v2_ * v2_; // Equivalent signed remainder; also used literally in primary Maze preset iteration.
    }
}

// Complete primaryOutDesr PlaceFillsInCanyon, independently source-positive fullAct2parent two-input call. ActualgenericVariant helper/GetRecord framework independently exact483.
// 0x0000000140302A30
void sub_0000000140302A30(unsigned char version, Level* pLevel)
{
    const int ids1[] = {0x191, 0x192, 0x196, 0x197, 0x193};
    const int ids2[] = {0x188, 0x189};
    DRLGOUTDESR_PlacePresetVariants(ids1, 5, 0, version, pLevel);
    DRLGOUTDESR_PlacePresetVariants(ids2, 2, 1, version, pLevel);
}
