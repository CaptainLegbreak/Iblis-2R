#include "D2Assert.h"

struct D2DamageStrc;
struct IAllocator_415AEB00;
__declspec(noalias) IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
union Tagged14005F1C0;
__declspec(noalias) void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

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
    char unk0x20[0x58];
    D2StatListStrc* pOwnerList;             // 0x78
    char unk0x80[0x60];
    void* pData;                            // 0xE0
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
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x38];
    unsigned char nBodyLoc;                 // 0x54
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    union
    {
        D2MonsterDataStrc* pMonsterData;    // 0x010
        D2ItemDataStrc* pItemData;          // 0x010
    };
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

__forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

struct Inventory
{
    unsigned int signature;                 // 0x00
};
struct Grid
{
    char unk0x00[0x18];
    D2UnitStrc** slots;                     // 0x18
};
struct Info;
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x0000000141995918
struct Game;
struct Unit;
struct Damage;
struct Damage_1403B5C20;
struct Object_1402019A0;
struct Unit_14027D6D0;
__declspec(noalias) void sub_00000001404491E0(Game* pGame, Object_1402019A0* pUnit, D2DamageStrc* pDamage);   // 0x00000001404491E0
__declspec(noalias) int MinDamage(unsigned char nVersion, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bMastery);   // 0x0000000140292F40
__declspec(noalias) int MaxDamage(unsigned char nVersion, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bMastery);   // 0x0000000140293180
__declspec(noalias) void sub_00000001402957C0(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pPercent);   // 0x00000001402957C0
__declspec(noalias) int sub_00000001403B5C20(Unit* pUnit, Damage_1403B5C20* pDamage, int nSkillId, int nSkillLevel);   // 0x00000001403B5C20
__declspec(noalias) void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
__declspec(noalias) D2UnitStrc* sub_0000000140286B70(Inventory* pInventory);   // 0x0000000140286B70
__declspec(noalias) Grid* INVENTORY_GetGrid(Inventory* pInventory, size_t nIndex, const Info* pInfo);   // 0x0000000140285100
__declspec(noalias) int IsA(void* pItem, int nItemType);   // 0x0000000140273980
__declspec(noalias) void sub_0000000140254D30(void* pOwner, Unit* pItem, int bEnable);   // 0x0000000140254D30
__declspec(noalias) void sub_00000001403955A0(Game* pGame, Unit* pAttacker, Unit* pDefender, Damage* pDamage, int nArg5, unsigned char nSrcDam);   // 0x00000001403955A0
__declspec(noalias) void sub_0000000140449360(Game* pGame, Object_1402019A0* pUnit, D2DamageStrc* pDamage);   // 0x0000000140449360

inline unsigned char ITEMS_GetBodyLocation(D2UnitStrc* pItem)
{
    unsigned char nBodyLoc = 0;
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        nBodyLoc = pItem->pItemData->nBodyLoc;
    return nBodyLoc;
}

// The item in the other hand.
inline D2UnitStrc* INVENTORY_GetOtherHandItem(Inventory* pInventory, D2UnitStrc* pWeapon)
{
    int nBodyLoc = 0;
    if (!pWeapon)
        return nullptr;
    if (pWeapon->dwUnitType == 4 && pWeapon->pItemData)
        nBodyLoc = pWeapon->pItemData->nBodyLoc;
    if (pInventory->signature != 0x1020304)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, reinterpret_cast<const Info*>(&g_GridInfo));
    if (!pGrid)
        return nullptr;
    return pGrid->slots[static_cast<unsigned char>(nBodyLoc) == 4 ? 5 : 4];
}

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & dwFlag;
    return 0;
}

// Whether the item is a weapon whose stats the unit has.
inline bool ITEMS_IsActiveWeapon(D2UnitStrc* pItem)
{
    if (!IsA(pItem, 45) || !pItem)
        return false;
    if (ITEMS_CheckItemFlag(pItem, 0x100) || ITEMS_CheckItemFlag(pItem, 0x4000))
        return false;
    D2StatListStrc* pStatList = pItem->stats;
    return pStatList && pStatList->pOwnerList && pStatList->pOwnerList->dwFlags < 0 && pStatList->pOwnerList->pData;
}

// Adds the kick damage of the unit to the damage and applies it, with the stats of its weapons left out meanwhile.
// 0x000000014044B990
void sub_000000014044B990(D2GameStrc* pGame, D2DamageStrc* pDamage, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId, int nSkillLevel)
{
    sub_00000001404491E0(reinterpret_cast<Game*>(pGame), reinterpret_cast<Object_1402019A0*>(pUnit), pDamage);
    pDamage->dwHitFlags |= 3;
    int nMinDamage = MinDamage(pGame->nItemsTxtVersion, pUnit, nSkillId, nSkillLevel, 0);
    int nMaxDamage = MaxDamage(pGame->nItemsTxtVersion, pUnit, nSkillId, nSkillLevel, 0);
    nMinDamage += DATATBLS_ApplyRatio(nMinDamage, pDamage->aDamage[5], 100);
    nMaxDamage += DATATBLS_ApplyRatio(nMaxDamage, pDamage->aDamage[5], 100);
    int nPercent = pDamage->aDamage[5];
    int nMinKick = 0;
    int nMaxKick = 0;
    sub_00000001402957C0(pUnit, &nMinKick, &nMaxKick, &nPercent);
    nMinKick <<= 8;
    nMaxKick <<= 8;
    nMinKick += DATATBLS_ApplyRatio(nMinKick, nPercent, 100);
    nMaxKick += DATATBLS_ApplyRatio(nMaxKick, nPercent, 100);
    nMinDamage += nMinKick;
    nMaxDamage += nMaxKick;
    pDamage->aDamage[4] += nMinDamage + SEED_RollLimitedRandomNumber(UNITS_GetSeed(pUnit), nMaxDamage - nMinDamage);
    sub_00000001403B5C20(reinterpret_cast<Unit*>(pUnit), reinterpret_cast<Damage_1403B5C20*>(pDamage), nSkillId, nSkillLevel);
    Inventory* pInventory = reinterpret_cast<Inventory*>(sub_000000014027D6D0(reinterpret_cast<Unit_14027D6D0*>(pUnit)));
    if (!pInventory)
        return;
    D2UnitStrc* pWeapon = sub_0000000140286B70(pInventory);
    D2UnitStrc* pOther = INVENTORY_GetOtherHandItem(pInventory, pWeapon);
    if (ITEMS_IsActiveWeapon(pWeapon))
        sub_0000000140254D30(pUnit, reinterpret_cast<Unit*>(pWeapon), 0);
    else
        pWeapon = nullptr;
    if (pOther && pOther != pWeapon && ITEMS_IsActiveWeapon(pOther))
        sub_0000000140254D30(pUnit, reinterpret_cast<Unit*>(pOther), 0);
    sub_00000001403955A0(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), reinterpret_cast<Unit*>(pTarget), reinterpret_cast<Damage*>(pDamage), 1, 0x80);
    sub_0000000140449360(reinterpret_cast<Game*>(pGame), reinterpret_cast<Object_1402019A0*>(pUnit), pDamage);
    if (pWeapon)
        sub_0000000140254D30(pUnit, reinterpret_cast<Unit*>(pWeapon), 1);
}
