#include <cstdint>

#include "D2Assert.h"
struct Path;struct Unit{int type;char pad4[0x34];Path*path;};struct Path{char pad[0x70];Unit*target;};struct Game{char pad[0x106];unsigned char version;};
void sub_0000000140378760(Game*,Unit*); // 0x0000000140378760
// iblis: differs actual complete SUnit.cpp718 validation has game/unit two-slot ABI; result ignored.
inline Unit* Target(Game*g,Unit*u){sub_0000000140378760(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto target=p->target;return target!=u?target:nullptr;}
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
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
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

// Non-original physical scalar-range zero views retained from the complete supported Damage class.
// Layout independently corroborated by current exact3991D0 copy source; no helper rework.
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
            int _unk24[4];
            int dwColdDamage;                        // +0x34
            int _unk38[2];
        };
        int aHead[0x10] = {};
    };
    DamageList damageList;                           // +0x40
    union
    {
        struct
        {
            int dwColdLen;
            int dwFrzLen;
            int _unk0x120[9];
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
    __forceinline ~D2DamageStrc() {}
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");




struct Damage;
void sub_000000014039BF90(Game* game,Unit* attacker,Unit* target,Damage* damage,unsigned char flag);   // 0x000000014039BF90
unsigned short SUNITDMG_GetResultFlags(Game* pGame, Unit* pAttacker, Unit* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014039BD10
// iblis: differs the same objects under the types this unit uses

// MONSTERMODE_AllocateTargetCombat: after Iblis-Codex's 1.14d body (Source/D2Game/MONSTER/MonsterEval.cpp), with the
// damage record and target lookup of the verified 0x1403B0A50.
// 0x000000014042E440
void MONSTERMODE_AllocateTargetCombat(Unit* pUnit, Game* pGame)
{
    Unit* pTarget = Target(pGame, pUnit);
    if (pTarget)
    {
        D2DamageStrc damage;
        damage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, 0, 0, 0);
        sub_000000014039BF90(pGame, pUnit, pTarget, (Damage*)&damage, 128);
    }
}
