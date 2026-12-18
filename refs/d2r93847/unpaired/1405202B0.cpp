// Seed, path and stat nomenclature follows D2MOO (MIT).
// Build-specific damage storage and coordinate layout follow the verified Warlock routines.
struct D2StatListStrc;
struct D2DynamicPathStrc;
struct WarlockDamageContext;

struct D2StaticPathStrc
{
    unsigned char pad0[0x10];
    int nX;
    int nY;
};

struct D2UnitStrc
{
    unsigned int dwUnitType;
    unsigned char pad4[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2StaticPathStrc* pStaticPath;
    };
};

struct D2GameStrc
{
    unsigned char pad0[0x106];
    unsigned char nDataSet;
};

struct D2SkillsTxt
{
    unsigned char pad0[0x6e];
    short nOverlay;
    unsigned int nTargetFilter;
    unsigned char pad74[0x10];
    int nRangeCalc;
    unsigned char pad88[0x1a];
    short nAuraState;
    unsigned char pada4[0xe2];
    unsigned short wResultFlags;
    unsigned int dwHitFlags;
    unsigned char pad18c[0x8];
    int nChanceCalc;
    int nConsumeChargeCalc;
};

struct D2SeedStrc
{
    unsigned int nLowSeed;
    unsigned int nHighSeed;
};

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator(); // 0x00000001412063C0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];
        unsigned long long nTaggedObject;
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

    __forceinline DamageCallbackObject* GetObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            if (nTaggedObject & 1)
            {
                DamageAllocator* const pAllocator = FOG_GetAllocator();
                const auto pfFree = pAllocator->pVTable->pfFree;
                auto* const pAllocation = GetObject();
                pfFree(pAllocator, pAllocation);
            }
            nTaggedObject = 1;
        }
    }
};

struct DamageListEntry { int words[3]; };

struct DamageList
{
    DamageListEntry* pData;
    unsigned long long nSize;
    long long nCapacity;
    DamageListEntry aInline[16];

    __forceinline DamageList()
        : pData(aInline), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    int aFieldsBeforeList[14];
    DamageList damageList;
    int aFieldsAfterList[16];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

using DamageFinderCallback = int (*)(const WarlockDamageContext*, D2UnitStrc*);

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char, int); // 0x0000000140097790
void sub_00000001402F4180(unsigned char, D2StatListStrc*); // 0x00000001402F4180
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc*, int); // 0x00000001402F5940
int STATLIST_GetStatValue(unsigned char, D2StatListStrc*, int, unsigned short); // 0x00000001402F5DF0
void sub_00000001402F7920(D2UnitStrc*, D2StatListStrc*); // 0x00000001402F7920
void STATLIST_SetStatIfListIsValid(unsigned char, D2StatListStrc*, int, int, unsigned short); // 0x00000001402F7C00
void STATES_ToggleState(D2UnitStrc*, int, int); // 0x00000001403354C0
int PATH_GetXPosition(D2DynamicPathStrc*); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc*); // 0x0000000140341A30
void UNITS_SetOverlay(D2UnitStrc*, int, int); // 0x0000000140349020
D2SeedStrc* sub_000000014034A1E0(D2UnitStrc*); // 0x000000014034A1E0
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
int sub_000000014034C2C0(D2UnitStrc*); // 0x000000014034C2C0
int sub_00000001403B5160(unsigned char, D2UnitStrc*, int, int, int); // 0x00000001403B5160
void SKILLS_IterateAuraTargets(D2GameStrc*, D2UnitStrc*, int, int, int, unsigned int, DamageFinderCallback, const D2DamageStrc*, int, const char*, int); // 0x00000001404327D0
bool sub_0000000140432C40(D2GameStrc*, D2UnitStrc*, const D2SkillsTxt*, int, int); // 0x0000000140432C40
void sub_0000000140437D00(D2UnitStrc*, D2DamageStrc*, int, int); // 0x0000000140437D00
void sub_0000000140438090(D2UnitStrc*, D2DamageStrc*, int, int); // 0x0000000140438090
D2UnitStrc* sub_0000000140490300(D2GameStrc*, D2UnitStrc*); // 0x0000000140490300
int sub_000000014051ED00_ApplyCopiedDamage(const WarlockDamageContext*, D2UnitStrc*); // 0x000000014051ED00
void SetUnitCastId(D2UnitStrc*, int);

static __forceinline unsigned int RollPercentage(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = pSeed->nHighSeed + 0x6ac690c5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed) % 100;
}

// 0x00000001405202B0
int sub_00000001405202B0(D2GameStrc* pGame, D2UnitStrc*, D2UnitStrc* pTarget, D2UnitStrc* pSource,
    const D2DamageStrc*, int nSkillId, int nSkillLevel, int nCastId)
{
    if (!pTarget || !pSource || sub_000000014034C2C0(pTarget))
        return 0;

    if (UNITS_GetUnitType(pSource) != 0 && UNITS_GetUnitType(pSource) != 1)
    {
        pSource = sub_0000000140490300(pGame, pSource);
        if (!pSource)
            return 0;
    }
    if (UNITS_GetUnitType(pSource) != 0 && UNITS_GetUnitType(pSource) != 1)
        return 0;

    const int nId = nSkillId;
    const D2SkillsTxt* pSkill = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nId);
    if (!pSkill)
        return 0;

    const int nChance = sub_00000001403B5160(pGame->nDataSet, pSource, pSkill->nChanceCalc, nId, nSkillLevel);
    if (static_cast<int>(RollPercentage(sub_000000014034A1E0(pTarget))) > nChance)
        return 0;

    int nX;
    switch (static_cast<int>(pTarget->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        nX = pTarget->pStaticPath->nX;
        break;
    default:
        nX = pTarget->pDynamicPath ? PATH_GetXPosition(pTarget->pDynamicPath) : 0;
        break;
    }

    int nY;
    switch (static_cast<int>(pTarget->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        nY = pTarget->pStaticPath->nY;
        break;
    default:
        nY = pTarget->pDynamicPath ? PATH_GetYPosition(pTarget->pDynamicPath) : 0;
        break;
    }

    D2DamageStrc tDamage{};
    sub_0000000140438090(pSource, &tDamage, nId, nSkillLevel);
    sub_0000000140437D00(pSource, &tDamage, nId, nSkillLevel);
    tDamage.wResultFlags |= pSkill->wResultFlags | 1;
    tDamage.dwHitFlags |= pSkill->dwHitFlags | 1;

    if (!sub_0000000140432C40(pGame, pTarget, pSkill, nId, nSkillLevel))
    {
        const int nRange = sub_00000001403B5160(pGame->nDataSet, pSource, pSkill->nRangeCalc, nId, nSkillLevel);
        SetUnitCastId(pSource, nCastId);
#line 3004 "D2Game\\src\\Skills\\SkillWar.cpp"
        SKILLS_IterateAuraTargets(pGame, pSource, nX, nY, nRange, pSkill->nTargetFilter, sub_000000014051ED00_ApplyCopiedDamage, &tDamage, 0, __FILE__, __LINE__);
        UNITS_SetOverlay(pTarget, pSkill->nOverlay, 0);
    }

    if (sub_00000001403B5160(pGame->nDataSet, pSource, pSkill->nConsumeChargeCalc, nId, nSkillLevel) > 0)
    {
        if (D2StatListStrc* pList = STATLIST_GetStatListFromUnitAndState(pTarget, pSkill->nAuraState))
        {
            const int nCharges = STATLIST_GetStatValue(pGame->nDataSet, pList, 0x54, 0) - 1;
            if (nCharges > 0)
                STATLIST_SetStatIfListIsValid(pGame->nDataSet, pList, 0x54, nCharges, 0);
            else
            {
                STATES_ToggleState(pTarget, pSkill->nAuraState, 0);
                sub_00000001402F7920(pTarget, pList);
                sub_00000001402F4180(pGame->nDataSet, pList);
            }
        }
    }

    return 1;
}
