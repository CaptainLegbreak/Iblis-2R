// 0x000000014044F2A0  Source/D2Game/Skills/SkillAss.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo050_DragonTail (1.14d 0x005D7180, Source/D2Game/SKILLS/SkillAss.cpp) and
// D2MOO (MIT): the kick releases the progressive charges and hits, then explodes for dwCalc[0] (+ stat 329) percent
// of the kick's physical damage as fire damage around the target. D2R copies the damage through its out-of-line copy.
#include "D2Assert.h"

struct D2UnitStrc;struct D2DynamicPathStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct Combat;
struct D2DynamicPathStrc{unsigned short p,x,p2,y;char gap[0x68];D2UnitStrc* target;};
struct D2UnitStrc{unsigned dwUnitType;unsigned cls;int id,mode;char gap[0x28];union{D2DynamicPathStrc* pDynamicPath;D2StaticPathStrc* pStaticPath;};char gap40[0x48];void* stats;char gap90[0x78];Combat* combat;char gap110[0x14];unsigned flags,flagsEx;char gap12C[0x91];unsigned char version;};
struct D2SkillsTxt
{
    char _unk0x00[0x84];
    unsigned int dwAuraRangeCalc;                    // +0x84
    char _unk0x88[0x108];
    unsigned int dwCalc[1];                          // +0x190
};

struct D2OptionalAreaStrc
{
    D2OptionalAreaStrc() : bHasValue(false) {}

    void* pBegin;                                    // +0x00
    void* pEnd;                                      // +0x08
    void* pCapacity;                                 // +0x10
    bool bHasValue;                                  // +0x18
};

struct DamageCallbackStorage;
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};

struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};

IAllocator_415AEB00* FOG_GetAllocator(); // 0x0000000140BB4BD0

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

struct Tagged14005F1C0;
__declspec(noalias) void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
inline void DamageCallbackStorage::Reset(){sub_000000014005F1C0((Tagged14005F1C0*)this);}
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
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
            pData = nullptr;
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
        };
        int aHead[0x10] = {};
    };
    DamageList damageList;                           // +0x40
    union
    {
        struct
        {
            int _unk0x118[11];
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
    __declspec(noalias) D2DamageStrc(const D2DamageStrc& tOther);   // 0x00000001403991D0
    __forceinline ~D2DamageStrc() {}
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

__declspec(noalias) void* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
inline const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char v,int id){return (const D2SkillsTxt*)sub_000000014006CD90(v,id);}
__declspec(noalias) void ValidateTarget(D2GameStrc*,D2UnitStrc*); // 0x0000000140378760
inline D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* game,D2UnitStrc* unit){ValidateTarget(game,unit);D2_ASSERT(unit);D2_ASSERT(unit->dwUnitType!=5);auto path=unit->pDynamicPath;if(!path)return nullptr;auto target=path->target;return target==unit?nullptr:target;}
struct Combat{char gap[8];int sourceType,sourceId,targetType,targetId;D2DamageStrc damage;Combat* next;};
inline D2DamageStrc* GetCombatDamage(D2UnitStrc* unit,D2UnitStrc* target){for(auto c=unit->combat;c;c=c->next)if(c->sourceType==(int)unit->dwUnitType&&c->sourceId==unit->id&&c->targetType==(int)target->dwUnitType&&c->targetId==target->id)return (D2DamageStrc*)((unsigned long long)c+0x18);return nullptr;}
__declspec(noalias) void ReleaseCharges(D2GameStrc*,D2UnitStrc*,int,D2DamageStrc*); // 0x000000014044AC50
__declspec(noalias) void sub_000000014039B150(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int,bool); // 0x000000014039B150
inline void UNITS_SetUnitFlag40(D2UnitStrc* u,int){u->flags|=0x40;}
inline int Dead(D2UnitStrc* u){if(u->flags&0x10000)return 1;switch(u->dwUnitType){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return (u->flagsEx&0x4000000)!=0;}}
__declspec(noalias) int Formula(unsigned char,D2UnitStrc*,unsigned,int,int); // 0x00000001402C1610
// iblis: differs typed unit prefix and unsigned expression offset view; actual canonical five call slots including leading dataset are retained.
struct StatList;struct StatRecord;
__declspec(noalias) StatRecord* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
__declspec(noalias) int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x0000000140250F10
inline int Stat(D2UnitStrc* u,int id,int){if(!u->stats)return 0;auto r=sub_00000001400F94C0(u->version,id);if(!r)return 0;return sub_0000000140250F10((StatList*)u->stats,id<<16,r);}
__declspec(noalias) void AreaDamage(D2GameStrc*,D2UnitStrc*,int,int,int,D2DamageStrc*,int,const D2OptionalAreaStrc&); // 0x00000001403AD930
inline int PATH_GetXPosition(D2DynamicPathStrc* p){D2_ASSERT(p);return p->x;}
inline int PATH_GetYPosition(D2DynamicPathStrc* p){D2_ASSERT(p);return p->y;}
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
    return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier)) / nDivisor;
}

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath) { return PATH_GetXPosition(pUnit->pDynamicPath); } else { return 0; }
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x000000014044F2A0
int sub_000000014044F2A0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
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

    D2DamageStrc* pDamage = GetCombatDamage(pUnit,pTarget);
    if (!pDamage)
    {
        return 0;
    }

    D2DamageStrc physDamage(*pDamage);
    ReleaseCharges(pGame, pUnit, nSkillId, pDamage);
    sub_000000014039B150(pGame, pUnit, pTarget, 0, true);
    UNITS_SetUnitFlag40(pUnit, 1);

    if (Dead(pUnit))
    {
        return 1;
    }

    D2DamageStrc fireDamage;
    const int nPercent = Formula(pGame->nDataSet,pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel) + Stat(pUnit, 329, 0);
    fireDamage.dwFireDamage = DATATBLS_ApplyRatio(physDamage.nTickCount, nPercent, 100);
    fireDamage.wResultFlags = 9;
    const int nRange = Formula(pGame->nDataSet,pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
    AreaDamage(pGame, pUnit, UNITS_GetClientX(pTarget), UNITS_GetClientY(pTarget), nRange, &fireDamage, 0, D2OptionalAreaStrc());
    return 1;
}

