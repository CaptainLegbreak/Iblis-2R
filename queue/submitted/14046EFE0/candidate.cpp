#include "D2Assert.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

typedef unsigned char uint8_t;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2UnitStrc
{
    char unk0x000[0x28];
    D2SeedStrc pSeed;                       // 0x028
};

struct D2GameStrc
{
    char unk0x000[0x106];
    uint8_t nItemsTxtVersion;               // 0x106
};

struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2DrlgRoomStrc
{
    char unk0x000[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x090
};

struct D2ActiveRoomStrc
{
    char unk0x000[0x18];
    D2DrlgRoomStrc* data;                   // 0x018
};

struct Record_1401B7560
{
    char unk0x000[0x1C0];
    int n1C0;                               // 0x1C0
    int n1C4;                               // 0x1C4
};

struct D2DataTablesStrc
{
    char unk0x0000[0x108];
    int actCount;                           // 0x0108
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct ClassRow_14164E460
{
    int aClass[3];                          // none, first, second
};
extern const ClassRow_14164E460 g_000000014164E460[16];   // 0x000000014164E460

struct Style_140377340
{
    int nValue;                             // 0x00
    unsigned char nFirst;                   // 0x04
    unsigned char nSecond;                  // 0x05
    unsigned char nThird;                   // 0x06
};

struct Block_140377340
{
    char aHeader[0x14];      // 0x00
    Style_140377340 tStyle;  // 0x14
    char aRest[0x3C - 0x1C]; // 0x1C (0x3C bytes in all)
};

struct Data_140377340
{
    char pad0[0x30];
    unsigned char nFlags;    // 0x30
    char pad31[0x78 - 0x31];
    Block_140377340 tBlock;  // 0x78
};

struct Unit_140377340
{
    int nType;               // 0x00
    char pad4[0x10 - 4];
    Data_140377340* pData;   // 0x10
};

struct Defaults_140377340
{
    char pad0[0x101];
    unsigned char nThird;    // 0x101
    char pad102[0x104 - 0x102];
    unsigned char nFirst;    // 0x104
    char pad105;
    unsigned char nSecond;   // 0x106
    char pad107;
    int nValue;              // 0x108
};

static __declspec(noinline) Style_140377340 sub_0000000140377340(Defaults_140377340*,Unit_140377340*);   // 0x0000000140377340
// The style for a unit: a type-1 unit whose data has flag 4 set uses its own, everything else the defaults.
// 0x0000000140377340
static Style_140377340 sub_0000000140377340(Defaults_140377340* pDefaults, Unit_140377340* pUnit)
{
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nThird = pDefaults->nThird;
    tStyle.nSecond = pDefaults->nSecond;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->nType == 1 && pUnit->pData && (pUnit->pData->nFlags & 4))
    {
        Block_140377340 tBlock = pUnit->pData->tBlock;
        return tBlock.tStyle;
    }
    return tStyle;
}

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned char DATATBLS_GetActFromLevel(unsigned char version, int level);   // 0x00000001402593D0
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90

inline D2DataTablesStrc* GetTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline int GetFirst(uint8_t nVersion, int nId)
{
    Record_1401B7560* pRecord = sub_000000014006CD90(nVersion, nId);
    if (!pRecord)
        return 0;
    return pRecord->n1C0;
}

inline int GetSecond(uint8_t nVersion, int nId)
{
    Record_1401B7560* pRecord = sub_000000014006CD90(nVersion, nId);
    if (!pRecord)
        return 0;
    return pRecord->n1C4;
}

inline int GetDifficulty(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    const Style_140377340 tStyle = sub_0000000140377340(reinterpret_cast<Defaults_140377340*>(pGame), reinterpret_cast<Unit_140377340*>(pUnit));
    // non-original: tells the compiler what a call to another unit would, that the memory may have changed
    _ReadWriteBarrier();
    return tStyle.nFirst;
}

inline int GetLevelId(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

union D2SeedValue
{
    unsigned long long lSeed;
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
};

__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    D2SeedValue tSeed;
    tSeed.lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = tSeed.nLowSeed;
    pSeed->nHighSeed = tSeed.nHighSeed;
    return pSeed->nLowSeed;
}

__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % (unsigned int)nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// The class of the monster that comes with the record's rolled kind (none, first or second), by difficulty and act.
// 0x000000014046EFE0
int sub_000000014046EFE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nId)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return 0;
    const int nAct = DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, GetLevelId(pRoom));
    if (nAct >= GetTables(pGame->nItemsTxtVersion)->actCount)
        return 0;
    const int nDifficulty = GetDifficulty(pGame, pUnit);
    const int nIndex = nAct + nDifficulty * GetTables(pGame->nItemsTxtVersion)->actCount;
    const int nRoll = SEED_RollLimitedRandomNumber(UNITS_GetSeed(pUnit), 100);
    const int nFirst = GetFirst(pGame->nItemsTxtVersion, nId);
    long long nKind = 0;
    if (nRoll < nFirst)
        nKind = 1;
    else if (nRoll < nFirst + GetSecond(pGame->nItemsTxtVersion, nId))
        nKind = 2;
    if (nIndex > 15)
        return 0;
    return g_000000014164E460[nIndex].aClass[nKind];
}
