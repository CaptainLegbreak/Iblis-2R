// Damage/storage types and stat terminology follow the verified Warlock hit routines and D2MOO (MIT).
struct D2UnitStrc;
struct D2GameStrc;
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
    int aFieldsBeforeAmount[7];
    int nAmount;
    int aOtherFields[8];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");


struct D2GameStrc
{
    char pad[0x106];
    unsigned char nTableSet;
};

struct D2SkillsTxt
{
    char pad[0x190];
    int dwCalc1;
    int dwCalc2;
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char, int); // 0x0000000140097790
int sub_00000001402F4D20(D2UnitStrc*); // 0x00000001402F4D20
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
int sub_000000014034C2C0(D2UnitStrc*); // 0x000000014034C2C0
bool sub_000000014038E870(D2UnitStrc*, unsigned int);   // 0x000000014038E870
int sub_00000001403B5160(unsigned char, D2UnitStrc*, int, int, int); // 0x00000001403B5160
void SUNITDMG_ExecuteMissileDamage(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, D2DamageStrc*); // 0x000000014044A9B0
void SUNITDMG_ExecuteEvents(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, D2DamageStrc*); // 0x000000014044CE80

// 0x000000014051F7B0
int sub_000000014051F7B0(D2GameStrc* pGame, D2UnitStrc*, D2UnitStrc* pTarget, D2UnitStrc* pSource,
    D2DamageStrc* pDamage, int nSkillId, int nSkillLevel)
{
    if (!pTarget || !pSource)
        return 0;
    if (UNITS_GetUnitType(pSource) != 0 && UNITS_GetUnitType(pSource) != 1)
        return 0;
    if (UNITS_GetUnitType(pTarget) != 1 || sub_000000014034C2C0(pTarget))
        return 0;

    const D2SkillsTxt* pSkill = SKILLS_GetSkillsTxtRecord(pGame->nTableSet, nSkillId);
    if (!pSkill)
        return 0;

    const int nCalc = sub_000000014038E870(pTarget, 14) ? pSkill->dwCalc2 : pSkill->dwCalc1;
    const float fThreshold = static_cast<float>(sub_00000001403B5160(pGame->nTableSet, pSource, nCalc, nSkillId, nSkillLevel)) / 100.0f;
    if (fThreshold <= 1.1920928955078125e-7f)
        return 0;

    const int nMaxLife = sub_00000001402F4D20(pTarget) >> 8;
    if (nMaxLife <= 0)
        return 0;
    const int nDamage = pDamage ? pDamage->nAmount : 0;
    const int nRemainingLife = STATLIST_UnitGetStatValue(pTarget, 6, 0) - nDamage;
    const int nCurrentLife = (nRemainingLife >= 256 ? nRemainingLife : 0) >> 8;
    if (fThreshold >= static_cast<float>(nCurrentLife) / static_cast<float>(nMaxLife))
    {
        constexpr unsigned short nResultFlag = 0x400;
        if (pDamage)
        {
            pDamage->wResultFlags |= nResultFlag;
        }
        else
        {
            D2DamageStrc tDamage{};
            tDamage.wResultFlags |= nResultFlag;
            SUNITDMG_ExecuteEvents(pGame, pSource, pTarget, 0, &tDamage);
            SUNITDMG_ExecuteMissileDamage(pGame, pSource, pTarget, &tDamage);
        }
    }
    return 1;
}

