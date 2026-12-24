#include "D2Assert.h"
struct Game{char gap[0x106];unsigned char version;char gap107[0x65];unsigned context;};struct AI{char gap[0x60];Game*game;int ownerId,ownerType;};struct Monster{char gap[0x38];AI*ai;};struct Record{short id;char gap2[0x66];short missile;char gap6A[0x12A];unsigned calc[3];};struct Skill{Record*record;Skill*next;char gap10[0x28];int level;char gap3C[8];int owner;};struct Skills{Skill*first;};struct Path{unsigned short p0,x,p4,y;char p8[8];int sx,sy;};struct Unit{int type,cls,id,mode;Monster*monster;char gap18[0x20];Path*path;char gap40[0xC0];Skills*skills;char gap108[0xB5];unsigned char version;};struct Rules{int maxLevel;};struct Tables{char gap[0x1200];void*skillNames;char gap1208[0x2F8];Rules*rules;};struct Slot{Tables*t;void*unused;};
extern Slot g_aDataTables[4]; // 0x141D259C0
// iblis: differs actual16B slots and known skill linker1200/gameplay rules1500.
int sub_00000001407622C0(void*,const char*); // 0x1407622C0
// iblis: differs complete primary FOG linker int result and current TEST EAX; majorityshort declaration weak.
Record*sub_0000000140067390(unsigned char,int); // 0x140067390
// iblis: differs actual Skill record payload with missile68/formula194..19C.
Unit*sub_000000014032BC80(Game*,int,int); // 0x14032BC80
// iblis: differs equivalent actual Game/Unit identities.
int sub_000000014024B130(Unit*,Skill*,int); // 0x14024B130
// iblis: differs complete primary BonusSkillLevel actual Unit/Skill identity, existing Game/Entry pointer names weak.
// Complete source BonusSkillLevel role, actual third0 retained.
int sub_000000014028D240(unsigned char,Unit*,unsigned,int,int); // 0x14028D240
// iblis: differs equivalent actual Unit identity and unsigned formula representation, all five inputs.
Unit*sub_0000000140363A40(Game*,int,Unit*,int,int,int,int,int,int,int,int); // 0x140363A40
// iblis: differs equivalent actual Game/Unit identities, full current eleven slots including ContextID.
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

IAllocator_415AEB00* FOG_GetAllocator(); // 0x0000000140B3AC60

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
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
inline void DamageCallbackStorage::Reset(){sub_000000014005EF70((Tagged14005F1C0*)this);}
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




void sub_0000000140351370(Game*,Unit*,int,int,int,D2DamageStrc*,int,int,void*,int); // 0x140351370
// Complete primary NearbyDamage tenformal role retained; no privatehelperbody/clobber claim.
inline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->sx;}if(u->path)return u->path->x;return 0;}inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->sy;}if(u->path)return u->path->y;return 0;}
inline unsigned Next(Game*g){auto old=g->context;auto n=old==0x7FFFFFFEu?1:old+1;g->context=n;return n;}
inline Unit*Owner(Unit*u){if(u->type==1&&u->monster){auto a=u->monster->ai;if(a&&a->game)return sub_000000014032BC80(a->game,a->ownerType,a->ownerId);}return nullptr;}
inline Skill*Find(Unit*u,int id){if(!u->skills)return nullptr;for(auto s=u->skills->first;s;s=s->next)if(s->record->id==id&&s->owner==-1)return s;return nullptr;}
inline int SkillLevel(Unit*u,Skill*s){if(!s)return 0;int n=s->level+sub_000000014024B130(u,s,0);if(n<0)n=0;int limit=GetTables(u->version)->rules->maxLevel;if(n>=limit)n=limit;return n;}
// Full MonsterUnique2690 plus source-known modern FireGolem skill-name/formula/owner extension; complete current Damage class.
// 0x1403DBC80
void sub_00000001403DBC80(Game*g,Unit*u,int mod,int unique){int x=X(u),y=Y(u);int skillId=sub_00000001407622C0(GetTables(g->version)->skillNames,"FireGolem");Record*r=skillId>0?sub_0000000140067390(g->version,skillId):nullptr;int missile=117;if(r&&r->missile>0)missile=r->missile;Unit*created=sub_0000000140363A40(g,missile,u,0,1,Next(g),0,0,x,y,1);if(!created)return;int physical=100,fire=100,radius=6;if(r){auto owner=Owner(u);if(owner){int level=SkillLevel(owner,Find(owner,skillId));physical=sub_000000014028D240(g->version,u,r->calc[0],skillId,level);fire=sub_000000014028D240(g->version,u,r->calc[1],skillId,level);radius=sub_000000014028D240(g->version,u,r->calc[2],skillId,level);}}D2DamageStrc damage;damage.nTickCount=physical<<8;damage.dwFireDamage=fire<<8;sub_0000000140351370(g,created,x,y,radius,&damage,0,0,nullptr,0x583);}

