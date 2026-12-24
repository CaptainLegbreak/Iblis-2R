// Full primary SkilPal315 Smite, modern source fields and proven current180BDamage kit; validated Win64 target identity model.
// non-original: validated Win64 identity view of actual self-target predicate, no extra reads or tagged-bit assumptions.
#include "D2Assert.h"
// Full supported557260+primarySkillAma Jab, exact454660 ordinary damage RAII kit. Actual bit0 constant is1; no table identity invented.
// 0x0000000140421100  Source/D2Game/Skills/SkillAma.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo007_Jab (1.14d, Source/D2Game/SKILLS/SkillAma.cpp) and D2MOO (MIT): one thrust
// of Jab, a rolled hit with dwCalc[0] percent more damage, an optional converted share and the skill's elemental
// damage, then the wear on the weapon.
struct D2UnitStrc;struct Path{char gap[0x70];D2UnitStrc*target;};struct ItemData{char gap[0x18];unsigned flags;};struct StatEntry{char gap[0x20];int state;char gap24[4];int skill,level;char gap30[0x38];StatEntry*next;};struct StatEx{char gap[0x1c];int flags;char gap20[0xb0];StatEntry*first,*second;char gapE0[0xa50];unsigned stateBits[4];};struct D2UnitStrc{int type,classId,id,mode;ItemData*data;char gap18[0x20];Path*path;char gap40[0x48];StatEx*stats;char gap90[0x94];unsigned flags;char gap128[0x95];unsigned char version;};


struct GamePrefix
{
    char _unk0x00[0x106];
    unsigned char version;                          // +0x106
};

struct D2SkillsTxt{char gap[0x29];unsigned char nFlags29;char gap2A[0x15c];unsigned short resultFlags;unsigned hitFlags;char gap18c[4];int dwCalc[4];char gap1a0[0xad];unsigned char nHitClass;char gap24e[0x36];unsigned char nEType;};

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

IAllocator_415AEB00* FOG_GetAllocator(); // 0x0000000140B3AC60

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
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
            sub_000000014005EF70((Tagged14005F1C0*)this);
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




const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char,int); // 0x0000000140067390
void Validate(GamePrefix*,D2UnitStrc*); // 0x000000014032D070
// iblis: differs complete ordinary caller uses gameRCX/unitRDX; older weak one-slot declaration cannot represent actual call; return unused.
inline D2UnitStrc* Target(GamePrefix*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;if(!path)return nullptr;auto w=reinterpret_cast<unsigned long long>(path->target);return reinterpret_cast<D2UnitStrc*>(w!=reinterpret_cast<unsigned long long>(u)?w:0);}
int sub_000000014023C6E0(D2UnitStrc*,D2UnitStrc*,int,int); // 0x000000014023C6E0
struct Inventory{unsigned magic;};struct BodySlots{D2UnitStrc*items[13];};struct Grid{char gap[0x18];BodySlots*slots;};
Inventory* GetPlayerData(D2UnitStrc*); // 0x0000000140236970
// iblis: differs same source-proven inventory pointer role/physicalABI as canonical definition.
extern const int g_00000001418A6950; // 0x00000001418A6950
Grid* sub_000000014023E110(Inventory*,int,const int*); // 0x000000014023E110
// Source-known inventory body-grid retrieval role, three physicalargs unchanged.
int sub_000000014022CD00(void*,int); // 0x000000014022CD00
inline D2UnitStrc* BodyLoc(Inventory*inv,int loc){if(!inv||inv->magic!=0x01020304)return nullptr;auto grid=sub_000000014023E110(inv,0,&g_00000001418A6950);if(!grid)return nullptr;return grid->slots->items[loc];}
inline unsigned ItemFlag(D2UnitStrc*i,unsigned mask){if(!i||i->type!=4)return 0;auto data=i->data;if(!data)return 0;return data->flags&mask;}
inline bool CanEquip(D2UnitStrc*i){return i&&!ItemFlag(i,0x100)&&!ItemFlag(i,0x4000);}
inline bool Shield(Inventory*inv,D2UnitStrc**out){if(!inv)return false;if(out)*out=nullptr;auto i=BodyLoc(inv,4);if(CanEquip(i)&&sub_000000014022CD00(i,51)){if(out)*out=i;return true;}i=BodyLoc(inv,5);if(CanEquip(i)&&sub_000000014022CD00(i,51)){if(out)*out=i;return true;}return false;}
struct Record_140214DE0{char gap[0x10f];unsigned char minDamage,maxDamage;char gap111[0xaf];};
Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned); // 0x0000000140214DE0
// iblis: differs actual record fields10F/110 inside proven1C0extent; physical typed record return unchanged.
struct Tables{char gap[0x2d0];int stateCount;};struct Slot{Tables*tables;void*unused;};extern Slot g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs actualcanonical16Bslots/current signedStateCount2D0 prefix.
inline int StateCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->stateCount;}
inline int CheckState(D2UnitStrc*u,int state){if(!u)return 0;switch(u->type){case 0:case 1:case 3:break;default:return 0;}if(state<0||state>=StateCount(u->version))return 0;auto data=u->stats;if(!data||data->flags>=0)return 0;return data->stateBits[state>>5]&(1u<<(state&31));}
inline StatEntry* FindState(D2UnitStrc*u,int state){D2_ASSERT(u);auto data=u->stats;if(data&&data->flags<0&&state){for(auto e=data->first;e;e=e->next)if(e->state==state)return e;for(auto e=data->second;e;e=e->next)if(e->state==state)return e;}return nullptr;}
int sub_000000014024BF80(unsigned char,D2UnitStrc*,int,int,int); // 0x000000014024BF80
int sub_000000014024C1C0(unsigned char,D2UnitStrc*,int,int,int); // 0x000000014024C1C0
// Complete primary actual min/max physical damage five-slot role, no callee body reconstruction.
int sub_000000014028D240(unsigned char,D2UnitStrc*,int,int,int); // 0x000000014028D240
int sub_0000000140349960(D2UnitStrc*,int,D2UnitStrc*,int,int,int,int,unsigned char); // 0x0000000140349960
// Complete primary Smite ApplyDamageBonuses eight-slot contract including true source damage BYTE.
void sub_0000000140369EF0(D2UnitStrc*,D2DamageStrc*,int,int); // 0x0000000140369EF0
unsigned short SUNITDMG_GetResultFlags(GamePrefix*,D2UnitStrc*,D2UnitStrc*,int,bool,int); // 0x00000001403507F0
void MONSTERMODE_UpdateModeAttackStats(D2UnitStrc*,int); // 0x00000001403D5DA0
void SUNITDMG_AllocCombat(GamePrefix*,D2UnitStrc*,D2UnitStrc*,D2DamageStrc*,unsigned char); // 0x0000000140350A70
void sub_000000014034FC30(GamePrefix*,D2UnitStrc*,D2UnitStrc*,int,bool); // 0x000000014034FC30
// 0x0000000140432170
int SKILLS_SrvDo150_Smite(GamePrefix*g,D2UnitStrc*u,int skill,int level){auto rec=SKILLS_GetSkillsTxtRecord(g->version,skill);if(!rec)return 0;auto target=Target(g,u);if(!target)return 0;if(!sub_000000014023C6E0(u,target,u->type==1?3:1,0))return 0;D2DamageStrc damage={};
 if(u&&u->type==0){D2UnitStrc*shield;if(!Shield(GetPlayerData(u),&shield))return 0;auto item=sub_0000000140214DE0(g->version,shield?shield->classId:-1);if(!item)return 0;int min=item->minDamage<<8,max=item->maxDamage<<8;
 if(CheckState(u,101)){auto list=FindState(u,101);if(list){int id=list->skill,lvl=list->level;min+=sub_000000014024BF80(g->version,u,id,lvl,1);max+=sub_000000014024C1C0(g->version,u,id,lvl,1);}}
 int pct=sub_000000014028D240(g->version,u,rec->dwCalc[0],skill,level);damage.nTickCount=sub_0000000140349960(u,0,shield,min,max,pct,0,128);
 int stun=sub_000000014028D240(g->version,u,rec->dwCalc[1],skill,level);if(rec->nEType>0){damage.dwConvPct=sub_000000014028D240(g->version,u,rec->dwCalc[3],skill,level);if(damage.dwConvPct>0)damage.nConvType=rec->nEType;}
 sub_0000000140369EF0(u,&damage,skill,level);damage._unk0x118[5]=stun;damage.dwHitFlags=2;damage.wResultFlags=SUNITDMG_GetResultFlags(g,u,target,0,(rec->nFlags29&1)!=0,0)|1;
 }else{MONSTERMODE_UpdateModeAttackStats(u,5);damage._unk0x118[5]=sub_000000014028D240(g->version,u,rec->dwCalc[1],skill,level);damage.wResultFlags=SUNITDMG_GetResultFlags(g,u,target,0,(rec->nFlags29&1)!=0,0);}
 if(damage.wResultFlags&1){damage.wResultFlags|=rec->resultFlags;damage.dwHitFlags|=rec->hitFlags;}damage.nEffectParam=0x65;SUNITDMG_AllocCombat(g,u,target,&damage,128);sub_000000014034FC30(g,u,target,0,true);return 1;}
