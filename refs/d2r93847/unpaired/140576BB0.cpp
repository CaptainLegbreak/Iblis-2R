// Adapted from Iblis-Codex SKILLS_SrvDo121_Rabies (1.14d, Source/D2Game/SKILLS/SkillDruid.cpp) and D2MOO (MIT), with
// the D2R strike of the verified Jab (0x140557260): the bite rolls its hit; a connecting bite infects the target
// (its poison state and the rabies missile, cast as the target, with the caster's cast id) and adds dwCalc[0]
// percent damage and the skill's elemental damage, then the strike goes through.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SkillStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x29];
    unsigned char nFlags29;                          // +0x29
    char _unk0x2A[0x162];
    int nEffectParam;                                // +0x18C
    unsigned int dwCalc[4];                          // +0x190
};

struct D2MissileStrc
{
    unsigned int dwFlags;                            // +0x00
    D2UnitStrc* pOwner;                              // +0x08
    D2UnitStrc* pOrigin;                             // +0x10
    D2UnitStrc* pTarget;                             // +0x18
    int nMissile;                                    // +0x20
    int nX;                                          // +0x24
    int nY;                                          // +0x28
    int nTargetX;                                    // +0x2C
    int nTargetY;                                    // +0x30
    int nGfxArg;                                     // +0x34
    int nVelocity;                                   // +0x38
    int nSkill;                                      // +0x3C
    int nSkillLevel;                                 // +0x40
    int nLoops;                                      // +0x44
    int _unk0x48[5];
    int nRange;                                      // +0x5C
    int _unk0x60[2];
    int nCastId;                                     // +0x68
    int _unk0x6C;
    int nInitFunc;                                   // +0x70
    int nInitArg;                                    // +0x74
    unsigned char pad0078[0x20];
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
int sub_0000000140337DA0(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bUnk);   // 0x0000000140337DA0
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140339040
int sub_000000014033E080(D2SkillStrc* pSkill, const char* szFile, int nLine);   // 0x000000014033E080
// iblis: differs this caller passes the file and line (rdx, r8d) of the 1.14d getter; the verified body does not read them
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
void sub_00000001403BD8A0(D2UnitStrc* pMissile, int nStep);   // 0x00000001403BD8A0
void sub_00000001403BDA20(D2UnitStrc* pMissile, int nValue);   // 0x00000001403BDA20
void sub_0000000140437D00(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140437D00
void sub_00000001404389B0(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nLength, int nSkillId);   // 0x00000001404389B0
void sub_000000014044B2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014044B2B0
void SUNITDMG_AllocCombat(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x000000014044B600
unsigned short SUNITDMG_GetResultFlags(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014044B720
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*);   // 0x00000001405371A0
int sub_0000000140571700(D2UnitStrc* pUnit, int nSkillId);   // 0x0000000140571700
int sub_0000000140574C90(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nLength, int nSkillId, int nSkillLevel);   // 0x0000000140574C90

// 0x0000000140576BB0
int SKILLS_SrvDo121_Rabies(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
#line 942 "D2Game\\src\\Skills\\SkillDruid.cpp"
    if (!pSkill || sub_000000014033E080(pSkill, __FILE__, __LINE__) != nSkillId)
    {
        return 0;
    }

    D2DamageStrc damage = {};
    damage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel), (pSkillsTxtRecord->nFlags29 & static_cast<unsigned char>(gdwBitMasks[0])) != 0, 0);
    if (damage.wResultFlags & 1)
    {
        const int nLength = sub_0000000140337DA0(pGame->nDataSet, pUnit, nSkillId, nSkillLevel, 1);
        const int nCastId = GetUnitCastId(pUnit);
        if (nSkillLevel > 0 && sub_0000000140574C90(pGame, pUnit, pTarget, nLength, nSkillId, nSkillLevel) && SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId))
        {
            const int nMissileId = sub_0000000140571700(pUnit, nSkillId);
            if (nMissileId > 0)
            {
                D2MissileStrc missileParams = {};
                missileParams.dwFlags = 0x8000;
                missileParams.nMissile = nMissileId;
                missileParams.pOwner = pTarget;
                missileParams.pOrigin = pTarget;
                missileParams.nSkill = nSkillId;
                missileParams.nSkillLevel = nSkillLevel;
                missileParams.nCastId = nCastId;
                missileParams.nRange = nLength;
                D2UnitStrc* pMissile = sub_00000001405371A0(pGame, &missileParams);
                if (pMissile)
                {
                    sub_00000001403BD8A0(pMissile, UNITS_GetUnitType(pUnit));
#line 892 "D2Game\\src\\Skills\\SkillDruid.cpp"
                    sub_00000001403BDA20(pMissile, UNITS_GetUnitId(pUnit, __FILE__, __LINE__));
                }
            }
        }

        if (pSkillsTxtRecord->nEffectParam)
        {
            damage.nEffectParam = pSkillsTxtRecord->nEffectParam;
        }

        damage.dwEnDmgPct = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
        sub_0000000140437D00(pUnit, &damage, nSkillId, nSkillLevel);
        sub_00000001404389B0(pUnit, &damage, nLength, nSkillId);
    }

    SUNITDMG_AllocCombat(pGame, pUnit, pTarget, &damage, 0x80);
    sub_000000014044B2B0(pGame, pUnit, pTarget, 0, true);
    return 1;
}
