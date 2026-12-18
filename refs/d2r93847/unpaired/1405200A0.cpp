// Damage flags and the two hit-processing interfaces follow D2MOO (MIT).
// The inline damage list and erased callback are specific to this build.
struct D2UnitStrc;
struct DamageAllocator;

struct D2GameStrc
{
    unsigned char pad0[0x106];
    unsigned char nDataSet;
};

struct D2SkillsTxt
{
    unsigned char pad0[0x190];
    int dwCalc;
};

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();  // 0x00000001412063C0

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

    __forceinline DamageList() : pData(aInline), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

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
    int aFieldsBeforeTickCount[4];
    int nTickCount;
    int aFieldsBeforeDamageList[9];
    DamageList damageList;
    int aFieldsBeforeCalculatedEffect[5];
    int nCalculatedEffect;
    int aOtherFields[10];
    DamageCallbackStorage callback;
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
int sub_000000014034F5A0(D2UnitStrc*);  // 0x000000014034F5A0
int GetUnitCastId(D2UnitStrc*);  // 0x000000014034B6C0
void SetUnitCastId(D2UnitStrc*, int);
int sub_00000001403B5160(unsigned char, D2UnitStrc*, int, int, int);  // 0x00000001403B5160
void SUNITDMG_ExecuteEvents(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, D2DamageStrc*);  // 0x000000014044CE80
void SUNITDMG_ExecuteMissileDamage(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, D2DamageStrc*);  // 0x000000014044A9B0

// 0x00000001405200A0
int sub_00000001405200A0(D2GameStrc* pGame, D2UnitStrc*, D2UnitStrc* pAttacker,
    D2UnitStrc* pDefender, int, int nSkillId, int nSkillLevel, int nCastId)
{
    if (!pAttacker || !pDefender || !sub_000000014034F5A0(pDefender))
        return 0;

    const int nId = nSkillId;
    const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nId);
    if (!pSkillsTxt)
        return 0;

    D2DamageStrc tDamage{};
    tDamage.wResultFlags = 0x24;
    tDamage.nTickCount = 0;
    tDamage.nCalculatedEffect = sub_00000001403B5160(pGame->nDataSet, pAttacker, pSkillsTxt->dwCalc, nId, nSkillLevel);

    int nOldCastId = GetUnitCastId(pDefender);
    SetUnitCastId(pDefender, nCastId);
    SUNITDMG_ExecuteEvents(pGame, pAttacker, pDefender, 1, &tDamage);
    SUNITDMG_ExecuteMissileDamage(pGame, pAttacker, pDefender, &tDamage);
    SetUnitCastId(pDefender, nOldCastId);
    return 1;
}

