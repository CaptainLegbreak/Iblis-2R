// 0x000000014056B170  Source/D2Game/Skills/SkillBar.cpp
// Adapted from Iblis-Codex SKILLS_ApplyLeapAttackDamage (1.14d 0x005DA660, Source/D2Game/SKILLS/SkillBar.cpp) and D2MOO
// (MIT), after the verified D2R strike 0x1405779E0: Leap Attack's landing hit on the target found for it, with the
// skill's damage, conversion and elemental damage, the overlay, and the end of the target's stun. D2R also applies the
// skill's aura states (0x140566BC0): the target state to the defender on a hit, otherwise the caster's own state.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x29];
    unsigned char nFlags29;                          // +0x29
    char _unk0x2A[0x44];
    short wSrvOverlay;                               // +0x6E
    char _unk0x70[0x30];
    short nAuraSourceState;                          // +0xA0
    short nAuraTargetState;                          // +0xA2
    char _unk0xA4[0xEC];
    unsigned int dwCalc[4];                          // +0x190
    char _unk0x1A0[0xAD];
    unsigned char nHitClass;                         // +0x24D
    char _unk0x24E[0x36];
    unsigned char nEType;                            // +0x284
};

struct D2SkillStrc;

struct D2DataTables
{
    char _unk0x00[0x298];
    unsigned long long nStatesTxtRecordCount;        // +0x298
    char _unk0x2A0[0xF90];
    unsigned long long nOverlayRecords;       // +0x1230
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
    bool bEffectEnabled;                             // +0x148
    unsigned char nConvType;                         // +0x149
    char _unk0x14A[0x2];
    int dwConvPct;                                   // +0x14C
    int _unk0x150[2];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

extern const unsigned int gdwBitMasks[32];   // 0x0000000141D996D0

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2SkillStrc* sub_000000014033DD40_GetSkill(D2UnitStrc* pUnit, int nSkillId, int nUnused);   // 0x000000014033DD40
D2UnitStrc* SKILLS_FindLeapAttackTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x000000014056AD90
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140339040
unsigned short SUNITDMG_GetResultFlags(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014044B720
int sub_00000001403495D0(D2UnitStrc* pUnit);   // 0x00000001403495D0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
void sub_0000000140437D00(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140437D00
void SUNITDMG_AllocCombat(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x000000014044B600
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
bool sub_0000000140566BC0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nState, int nSkillId, int nSkillLevel);   // 0x0000000140566BC0
void sub_000000014044B2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014044B2B0
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay, int nLayer);   // 0x0000000140349020
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int sub_00000001402F7920_Forward(D2UnitStrc* pUnit, void* pArg);   // 0x00000001402F7920
void sub_00000001402F4180(unsigned char nDataFlag, D2StatListStrc* pStatList);   // 0x00000001402F4180

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// The overlay count read through its own getter: NarrowCast was not inlined a third time in one function.
inline int DATATBLS_GetOverlayCount(unsigned char nDataSet)
{
    return NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nOverlayRecords);
}

static void SKILLS_ApplyHitStates(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pDefender, const D2DamageStrc* pDamage, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
#line 2379 "D2Game\\src\\Skills\\SkillBar.cpp"
    D2_ASSERT(pSkillsTxtRecord);
    if (!pSkillsTxtRecord)
    {
        return;
    }

    if (pSkillsTxtRecord->nAuraTargetState >= 0 && pSkillsTxtRecord->nAuraTargetState < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStatesTxtRecordCount)
        && (pDamage->wResultFlags & 1) && sub_0000000140566BC0(pGame, pDefender, pSkillsTxtRecord->nAuraTargetState, nSkillId, nSkillLevel))
    {
        return;
    }

    if (pSkillsTxtRecord->nAuraSourceState > 0 && pSkillsTxtRecord->nAuraSourceState < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStatesTxtRecordCount))
    {
#line 2404 "D2Game\\src\\Skills\\SkillBar.cpp"
        D2_ASSERT(pUnit);
        if (pUnit)
        {
            sub_0000000140566BC0(pGame, pUnit, pSkillsTxtRecord->nAuraSourceState, nSkillId, nSkillLevel);
        }
    }
}

// 0x000000014056B170
int SKILLS_ApplyLeapAttackDamage(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = sub_000000014033DD40_GetSkill(pUnit, nSkillId, 0);
#line 2434 "D2Game\\src\\Skills\\SkillBar.cpp"
    D2_ASSERT(pSkill);
    if (!pSkill)
    {
        return 0;
    }

    D2UnitStrc* pDefender = SKILLS_FindLeapAttackTarget(pGame, pUnit, pSkill);
    if (!pDefender)
    {
        return 0;
    }

    D2DamageStrc damage = {};
    damage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pDefender, SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel), (pSkillsTxtRecord->nFlags29 & static_cast<unsigned char>(gdwBitMasks[0])) != 0, 0);
    if (damage.wResultFlags & 1)
    {
        damage.wResultFlags |= 8;
        damage.nEffectParam = sub_00000001403495D0(pUnit);
        damage.dwHitFlags |= 0x20;
        damage.dwEnDmgPct = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
        if (pSkillsTxtRecord->nEType > 0)
        {
            damage.dwConvPct = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[3], nSkillId, nSkillLevel);
            if (damage.dwConvPct > 0)
            {
                damage.nConvType = pSkillsTxtRecord->nEType;
            }
        }

        sub_0000000140437D00(pUnit, &damage, nSkillId, nSkillLevel);

        unsigned char nSrcDam = pSkillsTxtRecord->nHitClass;
        if (!nSrcDam)
        {
            nSrcDam = 0x80;
        }

        SUNITDMG_AllocCombat(pGame, pUnit, pDefender, &damage, nSrcDam);
        SKILLS_ApplyHitStates(pGame, pUnit, pDefender, &damage, nSkillId, nSkillLevel);
        sub_000000014044B2B0(pGame, pUnit, pDefender, 0, true);

        if (pSkillsTxtRecord->wSrvOverlay > 0 && pSkillsTxtRecord->wSrvOverlay <= DATATBLS_GetOverlayCount(pGame->nDataSet))
        {
            UNITS_SetOverlay(pDefender, pSkillsTxtRecord->wSrvOverlay, 0);
        }

        D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pDefender, 21);
        if (pStatList)
        {
            sub_00000001402F7920_Forward(pDefender, pStatList);
            sub_00000001402F4180(pGame->nDataSet, pStatList);
        }
    }

    return 1;
}
