// 0x0000000140579E60  Source/D2Game/Skills/SkillMonst.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo103_DiabRun (1.14d 0x005CD380, Source/D2Game/SKILLS/SkillMonst.cpp), with the
// damage record of the verified 0x140564930: Diablo's run: start the run at the skill's start frame, loop it, and hit
// the target at the action frame. D2R tests the animation frames through UNITS_HasCrossedAnimationFrame.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillStrc
{
    char _unk0x00[0x2C];
    int nTargetType;                                 // +0x2C
    int nTargetGUID;                                 // +0x30
};

struct D2SkillsTxt
{
    char _unk0x00[0x188];
    unsigned int dwHitFlags;                         // +0x188
    int nEffectParam;                                // +0x18C
    unsigned int dwCalc[4];                          // +0x190
    char _unk0x1A0[0x18];
    int dwParam[8];                                  // +0x1B8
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
    int _unk0x118[5];
    int nCalculatedEffect;                           // +0x12C  (dwStunLen in Iblis-Codex)
    int _unk0x130[5];
    int nEffectParam;                                // +0x144  (dwHitClass in Iblis-Codex; the verified tree's name)
    bool bEffectEnabled;                             // +0x148
    unsigned char nConvType;                         // +0x149
    char _unk0x14A[0x2];
    int dwConvPct;                                   // +0x14C
    int _unk0x150[2];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int SKILLS_GetFlags(D2SkillStrc* pSkill);   // 0x000000014033CC00
void SKILLS_SetFlags(D2SkillStrc* ptSkill, int nValue);   // 0x000000014033EC20
void UNITS_SetFrameCount(D2UnitStrc* pUnit, int nFrames);   // 0x000000014034D8C0
void sub_000000014034D990(D2UnitStrc* pUnit, int nParam);   // 0x000000014034D990
bool UNITS_HasCrossedAnimationFrame(const D2UnitStrc* pUnit, int nFrame);   // 0x000000014034F540
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
void PATH_SetVelocity(D2DynamicPathStrc* pPath, int nVelocity, const char* szFile, int nLine);   // 0x0000000140342AE0
// iblis: differs the caller passes the file and line in r8/r9
void sub_0000000140342A70(D2DynamicPathStrc* pPath, int nType);   // 0x0000000140342A70
void sub_0000000140340E70(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nParam1, int nParam2);   // 0x0000000140340E70
int UNITS_GetActionFrame(const D2UnitStrc* pUnit);   // 0x0000000140349E30
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
int sub_0000000140348650(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nRange, int nUnused);   // 0x0000000140348650
void UNITS_ClearActionFrame(D2UnitStrc* pUnit);   // 0x0000000140348910
void sub_0000000140437000(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, const D2SkillsTxt* pSkillsTxtRecord, int nSkillId, int nSkillLevel, D2DamageStrc* pDamage, int nArg);   // 0x0000000140437000
void sub_0000000140438090(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140438090
void sub_0000000140437D00(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140437D00
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage);   // 0x000000014044CE80
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014044A9B0

static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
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

// 0x0000000140579E60
int SKILLS_SrvDo103_DiabRun(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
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

    if (SKILLS_GetFlags(pSkill) & 2)
    {
        SKILLS_SetFlags(pSkill, 0);
        UNITS_SetFrameCount(pUnit, pSkillsTxtRecord->dwParam[0]);
        sub_000000014034D990(pUnit, pSkillsTxtRecord->dwParam[1]);
        return 1;
    }

    if (UNITS_HasCrossedAnimationFrame(pUnit, pSkillsTxtRecord->dwParam[2]))
    {
        D2DynamicPathStrc* pPath = sub_000000014034AE80(pUnit);
        if (!pPath)
        {
            return 0;
        }

        int nBaseVelocity = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel) << 8;
        nBaseVelocity = nBaseVelocity > 256 ? nBaseVelocity : 256;

        const int nVelocityPct = STATLIST_UnitGetStatValue(pUnit, 67, 0);
#line 1884 "D2Game\\src\\Skills\\SkillMonst.cpp"
        nBaseVelocity = DATATBLS_ApplyRatio(nBaseVelocity, nVelocityPct, 100);
#line 1884 "D2Game\\src\\Skills\\SkillMonst.cpp"
        PATH_SetVelocity(pPath, nBaseVelocity, __FILE__, __LINE__);
        sub_0000000140342A70(pPath, 1);
        sub_0000000140340E70(pPath, pUnit, 0, 1);
        SKILLS_SetFlags(pSkill, 1);
        return 1;
    }

    if (UNITS_HasCrossedAnimationFrame(pUnit, pSkillsTxtRecord->dwParam[3]))
    {
        UNITS_SetFrameCount(pUnit, pSkillsTxtRecord->dwParam[4]);
        sub_000000014034D990(pUnit, pSkillsTxtRecord->dwParam[5]);
        return 1;
    }

    if (UNITS_GetActionFrame(pUnit) == 1)
    {
        D2UnitStrc* pTarget = SUNIT_GetServerUnit(pGame, pSkill->nTargetType, pSkill->nTargetGUID);
        if (pTarget && sub_0000000140348650(pUnit, pTarget, 0, 0))
        {
            UNITS_ClearActionFrame(pUnit);
            D2DamageStrc damage = {};
            sub_0000000140437000(pGame, pUnit, pTarget, pSkillsTxtRecord, nSkillId, nSkillLevel, &damage, 0);
            if (damage.wResultFlags & 1)
            {
                damage.dwHitFlags = pSkillsTxtRecord->dwHitFlags | 0x20;
                if (pSkillsTxtRecord->nEffectParam)
                {
                    damage.nEffectParam = pSkillsTxtRecord->nEffectParam;
                }

                sub_0000000140438090(pUnit, &damage, nSkillId, nSkillLevel);
                sub_0000000140437D00(pUnit, &damage, nSkillId, nSkillLevel);
                SUNITDMG_ExecuteEvents(pGame, pUnit, pTarget, 1, &damage);
                if (!STATLIST_UnitGetStatValue(pTarget, 6, 0))
                {
                    damage.wResultFlags |= 2;
                }

                SUNITDMG_ExecuteMissileDamage(pGame, pUnit, pTarget, &damage);
            }
        }
    }

    return 1;
}
