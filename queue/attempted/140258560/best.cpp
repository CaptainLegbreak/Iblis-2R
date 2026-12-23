#include <string.h>
#include <new>
#include <intrin.h>
#include "D2Assert.h"

struct Elem_140258960
{
    float aValues[2];
    int nValue;
};

struct Pair_140258960
{
    int nFirst;
    int nSecond;
};

struct Vec2_140258960
{
    float fX;
    float fY;
};

struct Quad_140258960
{
    int aValues[4];
};

struct Block_140258960
{
    int aValues[16];
};

void sub_0000000140259590(unsigned int* pValue);   // 0x0000000140259590

// A field kept scrambled in memory; a fresh one holds the scrambled form of its start value.
struct Scrambled_140258560
{
    unsigned int nValue;

    Scrambled_140258560()
    {
        nValue = 0xA54C90A4;
        sub_0000000140259590(&nValue);
        nValue = _rotr(_rotr(((nValue + 0x7843870B) ^ 0xDE7BACEB) + 0xBBC6BE23, 10), 7);
    }
};

struct D2SeedStrc
{
    unsigned int nLowSeed;
    unsigned int nHighSeed;
};

struct D2DrlgStrc;

struct Strc_140258960
{
    int n00;                            // 0x00 drlg type
    unsigned int n04;                   // 0x04 flags
    int n08;
    int n0C;
    void* p10;
    void* p18;                          // 0x18 maze record, preset info or outdoor info
    Scrambled_140258560 n20;            // 0x20
    Quad_140258960 t24;
    Elem_140258960 aElems[32];          // 0x34
    Strc_140258960* p1B8;               // 0x1B8 next level
    void* p1C0;
    D2DrlgStrc* p1C8;                   // 0x1C8 drlg
    int n1D0;
    void* p1D8;
    int n1E0;                           // 0x1E0 level type
    D2SeedStrc t1E4;                    // 0x1E4 seed
    void* p1F0;
    int n1F8;                           // 0x1F8 level id
    int n1FC;
    int n200;
    int n204;
    Block_140258960 t208;
    Vec2_140258960 t248;
    int n250;
    void* p258;

    Strc_140258960& operator=(const Strc_140258960& other);   // 0x0000000140258960
};

struct D2DrlgStrc
{
    char unk0x000[0x110];
    unsigned int dwFlags;               // 0x110
    char unk0x114[0x74C];
    int dwStartSeed;                    // 0x860
    char unk0x864[4];
    Strc_140258960* pLevel;             // 0x868
};

struct Record1402A06A0
{
    char unk0x00[0x30];
    int dwDrlgType;                     // 0x30
    int dwLevelType;                    // 0x34
};
Record1402A06A0* sub_00000001402A06A0(unsigned char nSlot, int nId);   // 0x00000001402A06A0

struct D2LvlPrestTxt
{
    char unk0x00[0x3C];
    int nFiles;                         // 0x3C
};
D2LvlPrestTxt* sub_00000001402A15D0(unsigned char nVersion, int nLevelId);   // 0x00000001402A15D0

struct D2LvlMazeTxt
{
    int dwLevelId;                      // 0x00
    char unk0x04[0x18];
};

struct D2DataTablesStrc
{
    char unk0x0[0x18F8];
    D2LvlMazeTxt* pLvlMazeTxt;          // 0x18F8
    unsigned long long nLvlMazeTxtRecords;   // 0x1900
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct Allocator
{
    virtual void S0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct Pool_140BC7C00;
struct Pool_15B2CC0;
extern Pool_15B2CC0 g_0000000141E14F00;   // 0x0000000141E14F00
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern _RTL_SRWLOCK g_0000000141E14F98; // 0x0000000141E14F98
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void* sub_0000000140BC8000(Pool_140BC7C00* pPool);   // 0x0000000140BC8000

struct Owner;
struct Item;
void sub_0000000140259330(unsigned char version, Owner* context, Item* level);   // 0x0000000140259330

struct D2DrlgPresetInfoStrc
{
    char unk0x00[8];
    int nPickedFile;                    // 0x08
    char unk0x0C[4];
};

typedef unsigned long long U64;
struct GridHeader
{
    int x;
    int y;
    int width;
    int height;
};
struct Grid
{
    GridHeader header;
    int flags;
    U64* cells;
    int* rows;
    Grid() : header(), flags(0), cells(nullptr), rows(nullptr) {}
};

struct D2DrlgOutdoorInfoStrc
{
    unsigned int dwFlags;               // 0x00
    char unk0x04[4];
    Grid pGrid[4];                      // 0x08
    char unk0xA8[0x340 - 0xA8];
};

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

inline D2LvlMazeTxt* DATATBLS_GetLvlMazeTxtRecordFromLevelId(unsigned char nVersion, int nLevelId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
    D2LvlMazeTxt* pEnd = pDataTables->pLvlMazeTxt + pDataTables->nLvlMazeTxtRecords;
    for (D2LvlMazeTxt* pRecord = pDataTables->pLvlMazeTxt; pRecord != pEnd; ++pRecord)
    {
        if (pRecord->dwLevelId == nLevelId)
        {
            return pRecord;
        }
    }
    D2_ASSERT(false);
    return nullptr;
}

inline void DRLGMAZE_InitLevelData(unsigned char nVersion, Strc_140258960* pLevel)
{
    pLevel->p18 = DATATBLS_GetLvlMazeTxtRecordFromLevelId(nVersion, pLevel->n1F8);
    sub_0000000140259330(nVersion, (Owner*)pLevel->p1C8, (Item*)pLevel);
}

inline void DRLGPRESET_InitLevelData(unsigned char nVersion, Strc_140258960* pLevel)
{
    sub_00000001407D0100();
    D2DrlgPresetInfoStrc* pPreset = (D2DrlgPresetInfoStrc*)reinterpret_cast<Allocator*>((char*)&allocator)->Alloc(sizeof(D2DrlgPresetInfoStrc), 16);
    memset(pPreset, 0, sizeof(D2DrlgPresetInfoStrc));
    D2LvlPrestTxt* pLvlPrestTxtRecord = sub_00000001402A15D0(nVersion, pLevel->n1F8);
    D2_ASSERT(pLvlPrestTxtRecord);

    pLevel->p18 = pPreset;

    const int nFiles = pLvlPrestTxtRecord->nFiles;
    if (nFiles)
    {
        pPreset->nPickedFile = SEED_RollLimitedRandomNumber(&pLevel->t1E4, nFiles);
    }
    else
    {
        pPreset->nPickedFile = -1;
    }

    sub_0000000140259330(nVersion, (Owner*)pLevel->p1C8, (Item*)pLevel);
}

inline void DRLGOUTDOORS_AllocOutdoorInfo(Strc_140258960* pLevel)
{
    sub_00000001407D0100();
    void* pMemory = reinterpret_cast<Allocator*>((char*)&allocator)->Alloc(sizeof(D2DrlgOutdoorInfoStrc), 16);
    memset(pMemory, 0, sizeof(D2DrlgOutdoorInfoStrc));
    pLevel->p18 = new (pMemory) D2DrlgOutdoorInfoStrc;
}

// 0x0000000140258560
Strc_140258960* DRLG_AllocLevel(unsigned char nVersion, D2DrlgStrc* pDrlg, int nLevelId)
{
    AcquireSRWLockExclusive(&g_0000000141E14F98);
    void* pMemory = sub_0000000140BC8000((Pool_140BC7C00*)&g_0000000141E14F00);
    ReleaseSRWLockExclusive(&g_0000000141E14F98);

    memset(pMemory, 0, sizeof(Strc_140258960));
    Strc_140258960* pLevel = new (pMemory) Strc_140258960;
    *pLevel = Strc_140258960();

    pLevel->p1C8 = pDrlg;
    pLevel->n1F8 = nLevelId;
    pLevel->n1E0 = sub_00000001402A06A0(nVersion, nLevelId)->dwLevelType;
    pLevel->n00 = sub_00000001402A06A0(nVersion, nLevelId)->dwDrlgType;

    D2_ASSERT(pDrlg);
    if (pDrlg->dwFlags & 1)
    {
        pLevel->n04 |= 0x10;
    }

    pLevel->t1E4.nLowSeed = pLevel->n1F8 + pLevel->p1C8->dwStartSeed;
    pLevel->t1E4.nHighSeed = 666;

    switch (pLevel->n00)
    {
    case 1:
        DRLGMAZE_InitLevelData(nVersion, pLevel);
        break;
    case 2:
        DRLGPRESET_InitLevelData(nVersion, pLevel);
        break;
    case 3:
        DRLGOUTDOORS_AllocOutdoorInfo(pLevel);
        break;
    default:
        break;
    }

    pLevel->p1B8 = pDrlg->pLevel;
    pDrlg->pLevel = pLevel;
    return pLevel;
}
