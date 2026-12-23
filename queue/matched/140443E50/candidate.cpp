#include "D2Assert.h"

struct D2DamageStrc;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];    // 0x00
        unsigned long long nTaggedObject;   // 0x00
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

    __forceinline DamageCallbackObject* getObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    __forceinline ~DamageCallbackStorage()
    {
        if (DamageCallbackObject* pObject = getObject())
        {
            pObject->~DamageCallbackObject();
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();                 // 0x00
    void (*pfFree)(DamageAllocator*, void*); // 0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;   // 0x00
};

struct DamageListEntry { int aWords[3]; };

struct DamageList
{
    DamageListEntry* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0xC0];                     // 0x18

    __forceinline DamageList() : pData(reinterpret_cast<DamageListEntry*>(aInline)), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    unsigned int dwHitFlags;                // 0x00
    unsigned short wResultFlags;            // 0x04
    unsigned short wExtra;                  // 0x06
    int aDamage[14];                        // 0x08
    DamageList damageList;                  // 0x40
    int aOtherFields[16];                   // 0x118
    DamageCallbackStorage callback;         // 0x158
};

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
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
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

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    const unsigned int nLow = static_cast<unsigned int>(lSeed);
    const unsigned int nHigh = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = nLow;
    pSeed->nHighSeed = nHigh;
    return nLow;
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

__forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

struct Unit;
struct D2AuraCallbackStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    void* pReserved;                        // 0x10
    void* pArgs;                            // 0x18
};
// What the area search hands on: a share of the target's life as damage.
struct D2LifeDamageArgsStrc
{
    int nMinDamage;                         // 0x00
    int nPercent;                           // 0x04
    int nMinLifePercent;                    // 0x08
    int nLength;                            // 0x0C
    int nElement;                           // 0x10
};
extern const int g_aElements[4];   // 0x0000000141732A60
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x0000000140256210
int sub_0000000140254590(Unit* pUnit, int nStat, unsigned short nLayer);   // 0x0000000140254590
D2DamageStrc* sub_0000000140399400(D2DamageStrc* pDamage, D2DamageStrc* pSource);   // 0x0000000140399400
struct Damage_1403B5C20;
void sub_00000001403B0620(Unit* pUnit, Damage_1403B5C20* pDamage, int nElement, int nDamage, int nLength, void* pResistStat, void* pElement);   // 0x00000001403B0620
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage);   // 0x0000000140398940
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014039A0C0

// Adds damage of an element, and gives the stat of the resistance to it.
inline int DAMAGE_AddElement(D2DamageStrc* pDamage, int nElement, int nDamage, int nLength)
{
    switch (nElement)
    {
    case 1:
        pDamage->aDamage[6] += nDamage;
        pDamage->aOtherFields[11] = 0x20;
        return 39;
    case 2:
        pDamage->aDamage[9] += nDamage;
        pDamage->aOtherFields[11] = 0x40;
        return 41;
    case 3:
        pDamage->aDamage[10] += nDamage;
        return 37;
    case 4:
        pDamage->aDamage[11] += nDamage;
        pDamage->aOtherFields[0] = nLength;
        pDamage->aOtherFields[11] = 0x30;
        return 43;
    case 5:
        pDamage->aDamage[12] += nDamage;
        pDamage->aDamage[13] = nLength;
        pDamage->aOtherFields[11] = 0x50;
        return 45;
    case 6:
        pDamage->aOtherFields[2] += nDamage;
        return -1;
    case 7:
        pDamage->aOtherFields[3] += nDamage;
        return -1;
    case 8:
        pDamage->aOtherFields[4] += nDamage;
        return -1;
    case 9:
        pDamage->aOtherFields[5] += nLength + nDamage;
        pDamage->aOtherFields[11] = 0x60;
        return -1;
    case 11:
        pDamage->aDamage[7] += nDamage;
        pDamage->aDamage[8] = nLength;
        return -1;
    case 12:
        pDamage->aDamage[11] += nDamage;
        pDamage->aOtherFields[1] = nLength;
        pDamage->aOtherFields[11] = 0x30;
        return 43;
    default:
        pDamage->aDamage[4] += nDamage;
        return -1;
    }
}

// Area callback: takes a share of the target's life as damage of an element, more of it the lower the target's resistance is.
// 0x0000000140443E50
int sub_0000000140443E50(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit)
{
    D2UnitStrc* pOwner = pAuraCallback->pOwner;
    D2LifeDamageArgsStrc* pArgs = static_cast<D2LifeDamageArgsStrc*>(pAuraCallback->pArgs);
    const int nLife = STATLIST_UnitGetStatValue(pUnit, 6, 0) >> 8;
    if (nLife < 1)
        return 0;
    if (pArgs->nMinLifePercent)
    {
        const int nMaxLife = STATLIST_GetMaxLifeFromUnit(pUnit) >> 8;
        if (nLife <= DATATBLS_ApplyRatio(nMaxLife, pArgs->nMinLifePercent, 100))
            return 0;
    }
    int nDamage = DATATBLS_ApplyRatio(nLife, pArgs->nPercent, 100);
    if (nLife - nDamage < 1)
        nDamage = nLife - 1;
    nDamage <<= 8;
    if (nDamage < pArgs->nMinDamage)
        nDamage = pArgs->nMinDamage;
    D2DamageStrc tDamage = {};
    int nElement = pArgs->nElement;
    int nLength = pArgs->nLength;
    if (nElement == 10)
    {
        nElement = g_aElements[static_cast<unsigned int>(SEED_RollRandomNumber(UNITS_GetSeed(pOwner))) & 3];
        if (nLength <= 0)
            nLength = 50;
    }
    const int nResistStat = DAMAGE_AddElement(&tDamage, nElement, nDamage, nLength);
    if (nResistStat >= 0)
    {
        const int nResistance = sub_0000000140254590(reinterpret_cast<Unit*>(pUnit), nResistStat, 0);
        if (nResistance < 0)
            nDamage = DATATBLS_ApplyRatio(nDamage, 100, 100 - nResistance);
    }
    {
        D2DamageStrc tEmpty = {};
        sub_0000000140399400(&tDamage, &tEmpty);
    }
    sub_00000001403B0620(reinterpret_cast<Unit*>(pOwner), reinterpret_cast<Damage_1403B5C20*>(&tDamage), nElement, nDamage, pArgs->nLength, nullptr, nullptr);
    tDamage.aOtherFields[11] |= 0xD;
    tDamage.wResultFlags = 0x4001;
    *reinterpret_cast<unsigned char*>(&tDamage.aOtherFields[12]) = 1;
    SUNITDMG_ExecuteEvents(pAuraCallback->pGame, pOwner, pUnit, 1, &tDamage);
    SUNITDMG_ExecuteMissileDamage(pAuraCallback->pGame, pOwner, pUnit, &tDamage);
    return 1;
}
