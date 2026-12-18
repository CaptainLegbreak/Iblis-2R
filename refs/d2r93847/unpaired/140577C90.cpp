// 0x0000000140577C90  Source/D2Game/Skills/SkillDruid.cpp
// Server skill start function 58 (Iblis-Codex SKILLS_SrvSt58_FireClaws, 1.14d; D2MOO, MIT): a melee hit that adds
// dwCalc[0] percent of elemental damage and the skill's own elemental damage when it lands.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x188];
    unsigned int dwHitFlags;                         // +0x188
    int nEffectParam;                                // +0x18C
    unsigned int dwCalc[4];                          // +0x190
    char _unk0x1A0[0xAD];
    unsigned char nHitClass;                         // +0x24D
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
    int _unk0x08[4];
    int nTickCount;                                  // +0x18  (dwPhysDamage in Iblis-Codex; the verified tree's name)
    int dwEnDmgPct;                                  // +0x1C
    int _unk0x20[8];
    DamageList damageList;
    int _unk0x118[11];
    int nEffectParam;                                // +0x144  (dwHitClass in Iblis-Codex; the verified tree's name)
    int _unk0x148[4];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
void sub_0000000140437000(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, const D2SkillsTxt* pSkillsTxtRecord, int nSkillId, int nSkillLevel, D2DamageStrc* pDamage, int nArg8);   // 0x0000000140437000
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
void sub_000000014044C030(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, int nArg5, unsigned char nSrcDam);   // 0x000000014044C030
void sub_0000000140437D00(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140437D00
void SUNITDMG_AllocCombat(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x000000014044B600

// 0x0000000140577C90
int SKILLS_SrvSt58_FireClaws(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 1;
    }

    D2DamageStrc damage = {};
    sub_0000000140437000(pGame, pUnit, pTarget, pSkillsTxtRecord, nSkillId, nSkillLevel, &damage, 0);
    if (damage.wResultFlags & 1)
    {
        damage.dwHitFlags |= 2;
        damage.dwHitFlags |= pSkillsTxtRecord->dwHitFlags;
        if (pSkillsTxtRecord->nEffectParam)
        {
            damage.nEffectParam = pSkillsTxtRecord->nEffectParam;
        }

        damage.dwEnDmgPct = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
        sub_000000014044C030(pGame, pUnit, pTarget, &damage, 0, pSkillsTxtRecord->nHitClass);
        sub_0000000140437D00(pUnit, &damage, nSkillId, nSkillLevel);
    }

    SUNITDMG_AllocCombat(pGame, pUnit, pTarget, &damage, 0x80);
    return 1;
}
