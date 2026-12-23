// Actual SkillItem.cpp711 EventFunc12_ApplyColdDamage; fixed skill-event table ordinal12.
#include "D2Assert.h"
struct D2GameStrc{char gap[0x16c];unsigned contextCounter;};struct StatList;struct StatRecord;struct Record_1400F94C0;
struct Seed{unsigned low,high;};
struct D2UnitStrc{int type;char gap4[0x24];Seed seed;char gap30[0x58];StatList*stats;char gap90[0x94];unsigned flags,flagsEx,context;char gap130[0x8d];unsigned char version;};
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc*,int,unsigned short); // 0x140254600
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x140250F10
inline int Stat(D2UnitStrc*u,int id,unsigned short layer){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto record=sub_00000001400F94C0(u->version,id);if(!record)return 0;return sub_0000000140250F10(list,(id<<16)+layer,reinterpret_cast<StatRecord*>(record));}
#define D2_MIN(a,b) ((a)<(b)?(a):(b))
#define D2_MAX(a,b) ((a)>(b)?(a):(b))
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



void SUNITDMG_ExecuteEvents(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int,D2DamageStrc*); // 0x140398940
void SUNITDMG_ExecuteMissileDamage(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,D2DamageStrc*); // 0x14039A0C0
// Non-original class identity for the proved ordinary per-hit context publication/restoration.
// Unsigned physical context IDs preserve full DWORD wrap and UINT_MAX null-game sentinel.
inline unsigned NextContext(D2GameStrc*game){if(!game)return~0u;unsigned old=game->contextCounter;unsigned next=old==0x7ffffffeu?1:old+1;game->contextCounter=next;return next;}
struct HitContextScope{D2UnitStrc*unit;unsigned old;HitContextScope(D2GameStrc*g,D2UnitStrc*u):unit(u),old(u->context){u->context=NextContext(g);}~HitContextScope(){unit->context=old;}};
// 0x1403C7300
int sub_00000001403C7300(D2GameStrc*game,int event,D2UnitStrc*attacker,D2UnitStrc*target,D2DamageStrc*input,int skillId,int level){
 int canBeAttacked=0;if(attacker&&target)canBeAttacked=(target->flags>>2)&1;if(!canBeAttacked)return 0;
 const int amount=STATLIST_UnitGetItemStatOrSkillStatValue(attacker,static_cast<unsigned>(skillId)>>16,static_cast<unsigned short>(skillId));if(amount<=0)return 0;
 const int defenderLevel=Stat(target,12,0);const int attackerLevel=Stat(attacker,12,0);int length=25;if(attackerLevel>defenderLevel){const int difference=attackerLevel-defenderLevel;length+=10*difference;}
 D2DamageStrc damage;
 // Non-original ordering of independent initial fields before publishing the damage flags.
 damage.dwColdLen=length;damage.dwColdDamage=amount<<8;damage.wResultFlags|=0x4021;damage.nEffectParam=0x3d;
 {HitContextScope scope(game,attacker);SUNITDMG_ExecuteEvents(game,attacker,target,1,&damage);SUNITDMG_ExecuteMissileDamage(game,attacker,target,&damage);}
 return 1;
}
