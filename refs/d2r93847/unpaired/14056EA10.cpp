// 0x000000014056EA10  Source/D2Game/Skills/SkillAss.cpp
// Server skill do function 142 (Iblis-Codex SKILLS_SrvDo142_ApplyAreaCombat, 1.14d; D2MOO, MIT): rolls the skill's
// physical and elemental damage once and applies it to every aura target in range through the area callback.
struct D2UnitStrc;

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
    char _unk0x88[0xFE];
    unsigned short wResultFlags;                     // +0x186
    unsigned int dwHitFlags;                         // +0x188
    int nEffectParam;                                // +0x18C
    char _unk0x190[0xBD];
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

// What the area callback gets: the skill, the damage to copy and how to resolve the hit.
struct D2SrvDo142Strc
{
    const D2SkillsTxt* pSkillsTxtRecord;             // +0x00
    D2DamageStrc* pDamage;                           // +0x08
    int nSkillId;                                    // +0x10
    int nSkillLevel;                                 // +0x14
    unsigned short nResultFlags;                     // +0x18
    unsigned int nHitFlags;                          // +0x1C
    unsigned char nSrcDam;                           // +0x20
};

struct D2AuraCallbackContextStrc;
typedef int (*AURACALLBACK)(D2AuraCallbackContextStrc* pContext, D2UnitStrc* pTarget);

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_0000000140571590(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140571590
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
void sub_0000000140438090(D2UnitStrc*, D2DamageStrc*, int, int);   // 0x0000000140438090
void sub_0000000140437D00(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140437D00
bool sub_0000000140432C40(D2GameStrc* pGame, D2UnitStrc* pUnit, const D2SkillsTxt* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x0000000140432C40
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, unsigned int nTargetFilter, AURACALLBACK pfCallback, void* pArgs, int nArg9, const char* szFile, int nLine);   // 0x00000001404327D0
// iblis: differs the callback and its argument are this function's own (D2SrvDo142Strc), not the Warlock payload the other callers pass
int sub_000000014056E360(D2AuraCallbackContextStrc* pContext, D2UnitStrc* pTarget);   // 0x000000014056E360

// 0x000000014056EA10
int SKILLS_SrvDo142_ApplyAreaCombat(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    int nRange = sub_0000000140571590(pGame, pUnit, nSkillId, nSkillLevel);
    if (!nRange)
    {
        nRange = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
    }

    D2DamageStrc damage = {};
    damage.dwHitFlags = 2;
    sub_0000000140438090(pUnit, &damage, nSkillId, nSkillLevel);
    sub_0000000140437D00(pUnit, &damage, nSkillId, nSkillLevel);
    if (pSkillsTxtRecord->nEffectParam)
    {
        damage.nEffectParam = pSkillsTxtRecord->nEffectParam;
    }

    D2SrvDo142Strc args;
    args.pSkillsTxtRecord = pSkillsTxtRecord;
    args.nSkillId = nSkillId;
    args.nSkillLevel = nSkillLevel;
    args.pDamage = &damage;
    args.nResultFlags = pSkillsTxtRecord->wResultFlags;
    args.nHitFlags = pSkillsTxtRecord->dwHitFlags;
    args.nSrcDam = pSkillsTxtRecord->nHitClass;
    if (!sub_0000000140432C40(pGame, pUnit, pSkillsTxtRecord, nSkillId, nSkillLevel))
    {
        SKILLS_IterateAuraTargets(pGame, pUnit, 0, 0, nRange, pSkillsTxtRecord->dwAuraFilter, sub_000000014056E360, &args, 0, "D2Game\\src\\Skills\\SkillAss.cpp", 3158);
    }

    return 1;
}
