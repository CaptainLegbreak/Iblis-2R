#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline unsigned long long SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return lSeed;
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return static_cast<unsigned int>(SEED_RollRandomNumber(pSeed)) % static_cast<unsigned int>(nMax);
    return static_cast<unsigned int>(SEED_RollRandomNumber(pSeed)) & (nMax - 1);
}

struct StatList;
struct StatRecord;
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

struct D2InventoryStrc;
struct Unit_14027D6D0;
void* Weapon(void* pObject);   // 0x00000001402826C0
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
struct Unit;
struct Inventory;
int sub_0000000140288A60(Unit* pUnit, Inventory* pInventory, unsigned char bUnused);   // 0x0000000140288A60

// Rolls the damage a unit does with what it holds, in 256ths.
// 0x0000000140480940
int sub_0000000140480940(D2UnitStrc* pUnit)
{
    int nMinDamage;
    int nMaxDamage;
    if (Weapon(pUnit))
    {
        if (sub_0000000140288A60(reinterpret_cast<Unit*>(pUnit), reinterpret_cast<Inventory*>(reinterpret_cast<D2InventoryStrc*>(sub_000000014027D6D0(reinterpret_cast<Unit_14027D6D0*>(pUnit)))), 0) == 2)
        {
            nMinDamage = STATLIST_UnitGetStatValue(pUnit, 23, 0);
            nMaxDamage = STATLIST_UnitGetStatValue(pUnit, 24, 0);
        }
        else
        {
            nMinDamage = STATLIST_UnitGetStatValue(pUnit, 21, 0);
            nMaxDamage = STATLIST_UnitGetStatValue(pUnit, 22, 0);
        }
    }
    else
    {
        nMinDamage = STATLIST_UnitGetStatValue(pUnit, 21, 0);
        if (nMinDamage <= 0)
            nMinDamage = 1;
        nMaxDamage = STATLIST_UnitGetStatValue(pUnit, 22, 0);
        if (nMaxDamage <= 1)
            nMaxDamage = 2;
    }
    nMinDamage <<= 8;
    nMaxDamage <<= 8;
    if (nMinDamage < 1)
        nMinDamage = 256;
    if (nMaxDamage <= nMinDamage)
        nMaxDamage = nMinDamage + 256;
    return nMinDamage + SEED_RollLimitedRandomNumber(UNITS_GetSeed(pUnit), nMaxDamage - nMinDamage);
}
