// 0x00000001405568E0  Source/D2Game/Skills/SkillAma.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo013_Fend_Zeal_Fury (1.14d 0x005DBC60, Source/D2Game/SKILLS/SkillAma.cpp) and
// D2MOO (MIT), with the D2R damage record of the verified 0x14056B170: one strike of a multi-hit melee skill on the
// remembered target (or the next one in reach), then, while strikes remain, the next target is picked and the
// attack animation rewound by skillstxt +0x1BC percent.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x29];
    unsigned char nFlags29;                          // +0x29
    char _unk0x2A[0x166];
    unsigned int dwCalc[4];                          // +0x190
    char _unk0x1A0[0x1C];
    int dwParam2;                                   // +0x1BC
    char _unk0x1C0[0x8D];
    unsigned char nHitClass;                         // +0x24D
    char _unk0x24E[0x36];
    unsigned char nEType;                            // +0x284
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
    char _unk0x28[0x4];
    int nTargetType;                                 // +0x2C
    int nTargetGUID;                                 // +0x30
};

struct DamageCallbackStorage;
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

    void Reset();

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            Reset();
        }
    }
};

// Frees the heap-held callback and marks the storage empty. Inlined into the zero-initialised damage's destructor,
// called out of line for the copied one. The second test reads the first byte (the tag bit) on its own, which keeps
// the original's re-read of the tagged word.
// 0x000000014007F5F0
inline void DamageCallbackStorage::Reset()
{
    if (nTaggedObject & 1)
    {
        DamageAllocator* const pAllocator = FOG_GetAllocator();
        const auto pfFree = pAllocator->pVTable->pfFree;
        void* pAllocation;
        if (aInlineData[0] & 1)
        {
            pAllocation = reinterpret_cast<void*>(nTaggedObject & ~1ull);
        }
        else
        {
            pAllocation = this;
        }
        pfFree(pAllocator, pAllocation);
    }
    nTaggedObject = 1;
}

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

// non-original: the zeroing of the scalar ranges is written through raw arrays, because the copy constructor
// (0x1404494B0) keeps this from being an aggregate that `= {}` would zero.
struct D2DamageStrc
{
    union
    {
        struct
        {
            unsigned int dwHitFlags;                 // +0x00
            unsigned short wResultFlags;             // +0x04
            unsigned short wExtra;                   // +0x06
            int _unk0x08[4];
            int nTickCount;                          // +0x18  (dwPhysDamage in Iblis-Codex; the verified tree's name)
            int dwEnDmgPct;                          // +0x1C
            int dwFireDamage;                        // +0x20
            int _unk0x24;
            int dwBurnLen;                           // +0x28
            int dwLtngDamage;                        // +0x2C
            int _unk0x30[3];
            int dwPoisLen;                           // +0x3C
        };
        int aHead[0x10] = {};
    };
    DamageList damageList;                           // +0x40
    union
    {
        struct
        {
            int dwColdLen;                           // +0x118
            int dwFrzLen;                            // +0x11C
            int nField0120;                          // +0x120
            int nField0124;                          // +0x124
            int _unk0x128;
            int nCalculatedEffect;                   // +0x12C
            int _unk0x130[5];
            int nEffectParam;                        // +0x144  (dwHitClass in Iblis-Codex; the verified tree's name)
            bool bEffectEnabled;                     // +0x148
            unsigned char nConvType;                 // +0x149
            int dwConvPct;                           // +0x14C
            int _unk0x150[2];
        };
        int aTail[0x10] = {};
    };
    DamageCallbackStorage callback;                  // +0x158

    D2DamageStrc() = default;
    D2DamageStrc(const D2DamageStrc& tOther);   // 0x00000001404494B0
    __forceinline ~D2DamageStrc() {}
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

extern const unsigned int gdwBitMasks[32];   // 0x0000000141D996D0

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int sub_00000001402153E0(D2UnitStrc* pUnit);   // 0x00000001402153E0
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
int sub_000000014034AA90(D2UnitStrc* pUnit);   // 0x000000014034AA90
int sub_0000000140348650(D2UnitStrc*, D2UnitStrc*, int, int);   // 0x0000000140348650
D2UnitStrc* sub_00000001404331D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, int nMonsterId, void* pCallback);   // 0x00000001404331D0
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140339040
unsigned short SUNITDMG_GetResultFlags(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014044B720
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
void sub_0000000140437D00(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140437D00
void SUNITDMG_AllocCombat(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x000000014044B600
void sub_000000014044B2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014044B2B0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int sub_000000014033AD00(const D2UnitStrc* pUnit, int nFrame);   // 0x000000014033AD00
void D2GAME_SKILLS_RewindSkillEx(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFlags);   // 0x00000001404914E0

inline int SKILLS_GetSkillParam2(unsigned char nDataSet, int nSkillId)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    return pSkillsTxtRecord->dwParam2;
}

// 0x00000001405568E0
int SKILLS_SrvDo013_Fend_Zeal_Fury(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    const int nAuraRange = sub_00000001402153E0(pUnit);
    const int nTargetGUID = pSkill->nTargetGUID;
    D2UnitStrc* pTarget = SUNIT_GetServerUnit(pGame, pSkill->nTargetType, nTargetGUID);
    const int nReach = sub_000000014034AA90(pUnit);
    if (!pTarget || !sub_0000000140348650(pUnit, pTarget, nReach, 0))
    {
        pTarget = sub_00000001404331D0(pGame, pUnit, 0, 0, nAuraRange, 0x100003, nTargetGUID, nullptr);
        if (!pTarget)
        {
            return 0;
        }
    }

    D2DamageStrc damage;
    damage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel), (pSkillsTxtRecord->nFlags29 & static_cast<unsigned char>(gdwBitMasks[0])) != 0, 0);
    if (damage.wResultFlags & 1)
    {
        damage.dwEnDmgPct = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
        if (pSkillsTxtRecord->nEType > 0)
        {
            damage.dwConvPct = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[3], nSkillId, nSkillLevel);
            if (damage.dwConvPct > 0)
            {
                damage.nConvType = pSkillsTxtRecord->nEType;
            }

            sub_0000000140437D00(pUnit, &damage, nSkillId, nSkillLevel);
        }
    }

    unsigned char nSrcDam = pSkillsTxtRecord->nHitClass;
    if (!nSrcDam)
    {
        nSrcDam = 0x80;
    }

    SUNITDMG_AllocCombat(pGame, pUnit, pTarget, &damage, nSrcDam);
    sub_000000014044B2B0(pGame, pUnit, pTarget, 0, true);

    if (UNITS_GetUsedSkill(pUnit) && --pSkill->nParam1 > 0)
    {
#line 1054 "D2Game\\src\\Skills\\SkillAma.cpp"
        D2UnitStrc* pNextTarget = sub_00000001404331D0(pGame, pUnit, 0, 0, nAuraRange, 0x20003, UNITS_GetUnitId(pTarget, __FILE__, __LINE__), nullptr);
        if (pNextTarget)
        {
            pSkill->nTargetType = UNITS_GetUnitType(pNextTarget);
#line 1058 "D2Game\\src\\Skills\\SkillAma.cpp"
            pSkill->nTargetGUID = UNITS_GetUnitId(pNextTarget, __FILE__, __LINE__);
            const int nFrames = sub_000000014033AD00(pUnit, 0);
            D2GAME_SKILLS_RewindSkillEx(pGame, pUnit, nFrames * (100 - SKILLS_GetSkillParam2(pGame->nDataSet, nSkillId)) / 100);
        }
    }

    return 0;
}
