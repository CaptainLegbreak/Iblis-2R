// Full primary SkillDruid.cpp1690 SKILLS_AllocTransformSkillCombat, exact matched3B07E0 caller proves three inputs.
// Modern table-set/ushort transform range and full Damage180 object are adapted from supported source and observed local fields.
#include "D2Assert.h"
struct StatList;struct StatRecord;struct Record_1400F94C0;struct Record_1401B7560;struct Unit_140254A60;struct Entry_140254A60;
struct D2UnitStrc;
struct Path{char gap[0x70];D2UnitStrc*target;};
struct D2UnitStrc{int type;char gap4[0x34];Path*path;char gap40[0x17D];unsigned char version;};
struct GamePrefix{char gap[0x106];unsigned char version;};
struct Table{char gap0[0x2C8];char*states;unsigned long long stateCount;char gap2D8[0x1C8];short*transforms;unsigned long long transformCount;char gap4B0[0xD40];int skillCount;};
struct TableSlot{Table*data;void*unused;};
extern TableSlot g_aDataTables[]; // 0x141E14C40
inline Table*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].data;}
inline char*StateRecord(unsigned char v,int id){auto t=GetTables(v);if(id<0)return nullptr;if((unsigned long long)id>=t->stateCount)return nullptr;return t->states+68ull*id;}
void Validate(GamePrefix*,D2UnitStrc*); // 0x140378760
inline Path*GetPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline D2UnitStrc*GetTarget(GamePrefix*g,D2UnitStrc*u){Validate(g,u);auto p=GetPath(u);if(!p)return nullptr;auto t=reinterpret_cast<unsigned long long>(p->target);return t!=reinterpret_cast<unsigned long long>(u)?reinterpret_cast<D2UnitStrc*>(t):nullptr;}
unsigned sub_000000014029D380(D2UnitStrc*,int); // 0x14029D380
Entry_140254A60*sub_0000000140254A60(Unit_140254A60*,int); // 0x140254A60
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int sub_0000000140250EA0(StatList*,int,StatRecord*); // 0x140250EA0
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
int sub_0000000140292CD0(D2UnitStrc*,int,int); // 0x140292CD0
inline int BaseStat(unsigned char v,StatList*list,int id){auto r=sub_00000001400F94C0(v,id);if(!r)return 0;return sub_0000000140250EA0(list,id<<16,reinterpret_cast<StatRecord*>(r));}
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
        };
        int aHead[0x10] = {};
    };
    DamageList damageList;                           // +0x40
    union
    {
        struct
        {
            int _unk0x118;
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



unsigned short SUNITDMG_GetResultFlags(GamePrefix*,D2UnitStrc*,D2UnitStrc*,int,bool,int); // 0x14039BD10
void SUNITDMG_AllocCombat(GamePrefix*,D2UnitStrc*,D2UnitStrc*,D2DamageStrc*,unsigned char); // 0x14039BF90
// 0x14046A490
int SKILLS_AllocTransformSkillCombat(GamePrefix*g,D2UnitStrc*u,int level){
 auto target=GetTarget(g,u);if(!target)return 1; // Retail modern no-target succeeds.
 int hit=0;unsigned char sourceDamage=0x80;
 auto tables=GetTables(g->version);auto first=tables->transforms;auto last=first+tables->transformCount;
 for(auto it=first;it!=last;++it){int state=*it;if(sub_000000014029D380(u,state)&&StateRecord(g->version,state)){
 auto list=reinterpret_cast<StatList*>(sub_0000000140254A60(reinterpret_cast<Unit_140254A60*>(u),state));if(list){int skill=BaseStat(g->version,list,350);if(skill>=0&&skill<GetTables(g->version)->skillCount){hit+=sub_0000000140292CD0(u,skill,level);auto row=sub_000000014006CD90(g->version,skill);if(row){auto value=*(reinterpret_cast<unsigned char*>(row)+0x24D);if(value)sourceDamage=value;}}}}}
 D2DamageStrc damage;damage.wResultFlags=SUNITDMG_GetResultFlags(g,u,target,hit,false,0);damage.nEffectParam=1;SUNITDMG_AllocCombat(g,u,target,&damage,sourceDamage);return 1;
}
