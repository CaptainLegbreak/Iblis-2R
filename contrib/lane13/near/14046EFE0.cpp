#include "D2Assert.h"
#include <intrin.h>

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2UnitStrc
{
    char unk0x00[0x28];
    D2SeedStrc pSeed;                       // 0x28
};
struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* pDrlgRoom;              // 0x18
};
struct D2SkillsTxt
{
    char unk0x000[0x1C0];
    int nParam1;                            // 0x1C0
    int nParam2;                            // 0x1C4
};
struct Style_140377340
{
    int nValue;              // 0x00
    unsigned char nFirst;    // 0x04
    unsigned char nSecond;   // 0x05
    unsigned char nThird;    // 0x06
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

// The style for a unit: a type-1 unit whose data has flag 4 set uses its own, everything else the defaults.
// 0x0000000140377340
static __declspec(noinline) Style_140377340 sub_0000000140377340(Defaults_140377340* pDefaults, Unit_140377340* pUnit)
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
    _ReadWriteBarrier();
    return tStyle;
}
struct D2DataTablesStrc
{
    char unk0x000[0x108];
    int nActCount;                          // 0x108
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct D2PotionCodesStrc
{
    int dwCodes[3];                         // 0x00: life, mana, rejuvenation
};
extern const D2PotionCodesStrc g_aFindPotionCodes[15];   // 0x000000014164E460

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x00000001402593D0
D2SkillsTxt* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    return pRoom->pDrlgRoom->pLevel->nLevelId;
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>((pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed) >> 32);
    return static_cast<unsigned int>(lSeed);
}

inline int SKILLS_GetParam1(D2GameStrc* pGame, int nSkillId)
{
    D2SkillsTxt* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    return pSkillsTxt ? pSkillsTxt->nParam1 : 0;
}

inline int SKILLS_GetParam2(D2GameStrc* pGame, int nSkillId)
{
    D2SkillsTxt* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!(pSkillsTxt)) { return 0; } else { return pSkillsTxt->nParam2; }
}

// The monster class that a summoning skill brings here: by difficulty and act, one of three kinds by the skill's two
// chances. 0 where there is none.
// 0x000000014046EFE0
int sub_000000014046EFE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return 0;
    const int nAct = DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, DUNGEON_GetLevelIdFromRoom(pRoom));
    if (nAct >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nActCount)
        return 0;
    const Style_140377340 tStyle = sub_0000000140377340(reinterpret_cast<Defaults_140377340*>(pGame), reinterpret_cast<Unit_140377340*>(pUnit));
    const int nIndex = tStyle.nFirst * DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nActCount + nAct;
    const int nRoll = SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100;
    unsigned int nKind = 0;
    const int nChance = SKILLS_GetParam1(pGame, nSkillId);
    if (nRoll < nChance)
        nKind = 1;
    else if (nRoll < nChance + SKILLS_GetParam2(pGame, nSkillId))
        nKind = 2;
    if (nIndex > 15)
        return 0;
    return g_aFindPotionCodes[nIndex].dwCodes[nKind];
}
