// 0x0000000140476600  Source/D2Game/Skills/SkillMonst.cpp
// Adapted from Iblis-Codex SKILLS_SrvSt47_Jump (1.14d, Source/D2Game/SKILLS/SkillMonst.cpp) and D2MOO (MIT): the
// leaper aims its jump past its target (twice the target's position minus its own) or at its path target, strikes the
// target with the D2R damage record (to-hit and always-hit from skills.txt), blocks the landing square and primes
// the jump (flags 0x80) for the do function.
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nItemsTxtVersion;                          // +0x106
};

struct JumpStaticPathView
{
    unsigned char pad0000[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    unsigned int classId;int id;unsigned char pad000C[0x2c];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        JumpStaticPathView* pStaticPath;               // +0x38
    };
    char gap40[0x48];struct Stats* stats;char gap90[0x70];struct SkillList* skills;char gap108[0xb5];unsigned char version;
};

struct D2SkillsTxt
{
    char _unk0x00[0x29];
    unsigned char nFlags29;                          // +0x29
    char _unk0x2A[0x15C];
    unsigned short wResultFlags;                     // +0x186
    unsigned int dwHitFlags;                         // +0x188
    unsigned int nEffectParam;                       // +0x18C  (dwHitClass in Iblis-Codex)
    unsigned int dwCalc[4];                          // +0x190
};

struct D2SkillStrc
{
    char _unk0x00[0x14];unsigned flags;char gap18[0xc];
    int nParam1;                                     // +0x24
    int nParam2;                                     // +0x28
    int nTargetType;                                 // +0x2C
    int nTargetGUID;                                 // +0x30
};

struct D2OptionalAreaStrc
{
    D2OptionalAreaStrc() : bHasValue(false) {}

    void* pBegin;                                    // +0x00
    void* pEnd;                                      // +0x08
    void* pCapacity;                                 // +0x10
    bool bHasValue;                                  // +0x18
};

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

struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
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
            sub_000000014005F1C0((Tagged14005F1C0*)this);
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
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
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
    int _unk0x118[2];int life,mana;int _unk0x128[7];
    int nEffectParam;                                // +0x144  (dwHitClass in Iblis-Codex; the verified tree's name)
    bool bEffectEnabled;                             // +0x148
    unsigned char nConvType;                         // +0x149
    char _unk0x14A[0x2];
    int dwConvPct;                                   // +0x14C
    int _unk0x150[2];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");




struct D2DynamicPathStrc{char gap[2];unsigned short x;char gap4[2];unsigned short y;char gap8[8];unsigned short firstX,firstY;char gap14[0x5c];D2UnitStrc*target;};
struct SkillList{char gap[0x18];D2SkillStrc*used;};
struct Stats{char gap[0x1c];int flags;};
struct Tables{char gap[0x2d0];int count;};struct Slot{Tables*t;void*other;};
extern Slot g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs same sixteen-byte canonical table slots, actual DWORD state-count2D0 view only.
void Validate(D2GameStrc*,D2UnitStrc*); // 0x0000000140378760
// iblis: differs actual two observed gameplay validation formals; opaque body unchanged.
__forceinline unsigned char DataSet(D2UnitStrc*u){D2_ASSERT(u);if(u)return u->version;return 0;}
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->count;}

void* SKILLS_GetSkillsTxtRecord(unsigned char nItemsTxtVersion, int nSkill);   // 0x000000014006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
__forceinline int UNITS_GetUnitType(D2UnitStrc*u){if(!u)return 6;return u->dwUnitType;}
__forceinline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc*u){D2_ASSERT(u);return u->skills?u->skills->used:nullptr;}
__forceinline D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(UNITS_GetUnitType(u)!=5);return u->pDynamicPath;}
// non-original: internal predicate view of actual StateCheck mask consumed only in a condition; no public callee contract changed.
__forceinline bool STATES_CheckState(D2UnitStrc*u,int state){switch(UNITS_GetUnitType(u)){case 0:case 1:case 3:if(state>=0&&state<Count(DataSet(u))){auto s=u->stats;return s&&s->flags<0&&(reinterpret_cast<unsigned*>(reinterpret_cast<unsigned char*>(s)+0xB30)[state>>5]&(1u<<(state&31)))!=0;}}return 0;}
__forceinline D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->dwUnitType!=5);auto p=u->pDynamicPath;if(!p)return nullptr;/* non-original Win64 identity representation, no extra reads/tagged assumptions. */ auto word=reinterpret_cast<unsigned long long>(p->target);return reinterpret_cast<D2UnitStrc*>(word!=reinterpret_cast<unsigned long long>(u)?word:0);}
int UNITS_GetPathTargetX(D2UnitStrc* pUnit);   // 0x000000014027DA70
int UNITS_GetPathTargetY(D2UnitStrc* pUnit);   // 0x000000014027DAD0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
// iblis: differs same opaque ordinary Room pointer identity and complete three-slot ABI; private room prefix has no altered fields.
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140292CD0
// iblis: differs same source-known ordinary Unit pointer prefix, three formals and return unchanged.
unsigned short SUNITDMG_GetResultFlags(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014039BD10
int sub_00000001402C1610(unsigned char nItemsTxtVersion, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
// iblis: differs same Unit pointer prefix and actual unsigned formula bits; all five physical slots unchanged.
void sub_00000001403B5C20(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x00000001403B5C20
void SUNITDMG_AllocCombat(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x000000014039BF90

__forceinline int UNITS_GetUnitId(D2UnitStrc*u,const char*,int){D2_ASSERT(u);return u->id;}
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x000000014026CF30
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nCollisionPattern, int nCollisionMask);   // 0x00000001402AC4B0
void SUNIT_SetUninterruptable(D2UnitStrc* pUnit, int bSetUninterruptable);   // 0x000000014037A2E0
__forceinline void SKILLS_SetFlags(D2SkillStrc*s,int value){D2_ASSERT(s);s->flags=value;}
__forceinline int PATH_GetXPosition(D2DynamicPathStrc*p){D2_ASSERT(p);return p->x;}
__forceinline int PATH_GetYPosition(D2DynamicPathStrc*p){D2_ASSERT(p);return p->y;}

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if(pUnit->pDynamicPath)return PATH_GetXPosition(pUnit->pDynamicPath);return 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if(pUnit->pDynamicPath)return PATH_GetYPosition(pUnit->pDynamicPath);return 0;
    }
}

// 0x0000000140476600
int SKILLS_SrvSt47_Jump(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = (const D2SkillsTxt*)SKILLS_GetSkillsTxtRecord(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    if (!sub_000000014034AE80(pUnit))
    {
        return 0;
    }

    if (STATES_CheckState(pUnit, 1))
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    int nX;
    int nY;
    if (!pTarget)
    {
        nX = UNITS_GetPathTargetX(pUnit);
        nY = UNITS_GetPathTargetY(pUnit);
        pSkill->nTargetGUID = -1;
    }
    else
    {
        const int nTargetX = UNITS_GetClientX(pTarget);
        const int nTargetY = UNITS_GetClientY(pTarget);
        nX = 2 * nTargetX - UNITS_GetClientX(pUnit);
        nY = 2 * nTargetY - UNITS_GetClientY(pUnit);
    }

    D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pUnit), nX, nY);
    if (!pRoom)
    {
        return 0;
    }

    if (pTarget)
    {
        D2DamageStrc damage{};
        damage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel), (pSkillsTxtRecord->nFlags29 & static_cast<unsigned char>(1u)) != 0, 0);
        if (damage.wResultFlags & 1)
        {
            damage.wResultFlags |= pSkillsTxtRecord->wResultFlags;
            damage.dwHitFlags |= pSkillsTxtRecord->dwHitFlags;
            if (pSkillsTxtRecord->nEffectParam)
            {
                damage.nEffectParam = pSkillsTxtRecord->nEffectParam;
            }

            damage.dwEnDmgPct = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
            sub_00000001403B5C20(pUnit, &damage, nSkillId, nSkillLevel);
        }

        SUNITDMG_AllocCombat(pGame, pUnit, pTarget, &damage, 0x80);
        pSkill->nTargetType = UNITS_GetUnitType(pTarget);
        pSkill->nTargetGUID = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
    }
    else
    {
        pSkill->nTargetGUID = -1;
    }

    COLLISION_SetMaskWithPattern(pRoom, nX, nY, PATH_GetUnitCollisionPattern(pUnit), 0x100);
    SUNIT_SetUninterruptable(pUnit, 1);
    pSkill->nParam1 = nX;
    pSkill->nParam2 = nY;
    SKILLS_SetFlags(pSkill, 0x80);
    return 1;
}






