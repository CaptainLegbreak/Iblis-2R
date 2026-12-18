// 0x000000014056ECB0  D2Game\src\Skills\SkillAss.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo053_ApplyAreaDamage (1.14d 0x005D7B60). D2R skips a dead caster, uses the
// 0x1405202B0 damage record (with its callback storage and inline list), and lets 0x140432C40 take over before the
// aura iteration (callback 0x14056E4C0).
struct D2UnitStrc;
struct D2StatListStrc;
struct D2WarlockDamageContext;
struct D2WarlockDamagePayload;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x70];
    unsigned int dwAuraFilter;                       // +0x70
    char _unk0x74[0x10];
    int dwAuraRangeCalc;                             // +0x84
    char _unk0x88[0x104];
    int nEffectParam;                                  // +0x18C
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
    int aFieldsAfterList[11];
    int nEffectParam;                                  // +0x144
    int aFieldsAfterHitClass[4];
    DamageCallbackStorage callback;
};

using DamageFinderCallback = int (*)(D2WarlockDamageContext*, D2UnitStrc*);

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char, int); // 0x0000000140097790
int sub_000000014034C2C0(D2UnitStrc*); // 0x000000014034C2C0
int sub_0000000140571590(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140571590
int sub_00000001403B5160(unsigned char, D2UnitStrc*, unsigned int, int, int); // 0x00000001403B5160
void sub_0000000140437D00(D2UnitStrc*, D2DamageStrc*, int, int); // 0x0000000140437D00
void sub_0000000140438090(D2UnitStrc*, D2DamageStrc*, int, int); // 0x0000000140438090
bool sub_0000000140432C40(D2GameStrc*, D2UnitStrc*, const D2SkillsTxt*, int, int); // 0x0000000140432C40
void SKILLS_IterateAuraTargets(D2GameStrc*, D2UnitStrc*, int, int, int, unsigned int, DamageFinderCallback, const D2WarlockDamagePayload*, int, const char*, int); // 0x00000001404327D0
int sub_000000014056E4C0_ApplyCopiedDamage(D2WarlockDamageContext*, D2UnitStrc*); // 0x000000014056E4C0

// 0x000000014056ECB0
int SKILLS_SrvDo053_ApplyAreaDamage(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord || sub_000000014034C2C0(pUnit))
    {
        return 0;
    }

    int nAuraRange = sub_0000000140571590(pGame, pUnit, nSkillId, nSkillLevel);
    if (!nAuraRange)
    {
        nAuraRange = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
    }

    D2DamageStrc damage{};
    damage.dwHitFlags = 2;
    sub_0000000140438090(pUnit, &damage, nSkillId, nSkillLevel);
    sub_0000000140437D00(pUnit, &damage, nSkillId, nSkillLevel);
    if (pSkillsTxtRecord->nEffectParam)
    {
        damage.nEffectParam = pSkillsTxtRecord->nEffectParam;
    }

    if (!sub_0000000140432C40(pGame, pUnit, pSkillsTxtRecord, nSkillId, nSkillLevel))
    {
#line 3069 "D2Game\\src\\Skills\\SkillAss.cpp"
        SKILLS_IterateAuraTargets(pGame, pUnit, 0, 0, nAuraRange, pSkillsTxtRecord->dwAuraFilter, sub_000000014056E4C0_ApplyCopiedDamage, (const D2WarlockDamagePayload*)&damage, 0, __FILE__, __LINE__);
    }

    return 1;
}
