#include "D2Assert.h"
struct Game{char a[0x106];unsigned char version;};struct SkillRow{short id;char a2[0x110];signed char petType;char a113;unsigned petMax;};
struct Skill{SkillRow*row;Skill*next;char a10[0x28];int level;char a3C[8];int owner;};struct Skills{Skill*first;};struct Record_140362190{char bytes[32];};
struct PlayerData{char a[0x98];Record_140362190**pets;};struct Unit{int type,cls,id,mode;PlayerData*data;char a18[0xE8];Skills*skills;char a108[0xB5];unsigned char version;};
struct Object_1402019A0;struct Unit_140292180;struct Skill_140292180;struct Record_1401B7560;
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
int sub_0000000140292180(Unit_140292180*,Skill_140292180*,int); // 0x0000000140292180
// iblis: differs same known Unit/Skill physical prefixes and actual three inputs inclflag0; complete primaryBonus helper staysopaque.
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
void sub_0000000140363180(Game*,Unit*,int,int,bool); // 0x0000000140363180
// Source-known SetPetLimit; all five observed inputs retained including modern finalfalse, no unused-role assumption.
Record_140362190*sub_0000000140362190(unsigned char,Record_140362190**,int); // 0x0000000140362190
struct Node_140362D30;
void sub_0000000140362D30(void*,void*,Node_140362D30*); // 0x0000000140362D30
struct IAllocator_415AEB00{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// Actual virtual allocator fifthFree slot from independentlyexact28B320; no allocator bodywork.
struct CounterArray{int*data;unsigned long long count,capacity;int local[22];CounterArray():data(local),capacity(0x8000000000000016ull){count=1;local[0]=0;}~CounterArray(){if(!(capacity&0x8000000000000000ull)){auto old=data;sub_0000000140BB4BD0()->Free(old);}}};
void sub_00000001402BD120(CounterArray*,unsigned long long,const int*); // 0x00000001402BD120
// Source-known actual zero-filled counter resize, fullthreeinputs; modernArray22inline representation explicit fromownedparent, not classicfixed256 extent.
struct PetType{char a[0xE];short baseMax;char a10[0xB8];};struct MaxLevel{int value;};
struct Tables{char a[0x12F8];PetType*petTypes;unsigned long long count;char a1308[0x1F8];MaxLevel*maxLevel;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
__forceinline int Count(unsigned char v){return int(GetTables(v)->count);}
__forceinline const int&Max(Unit*u){unsigned char v=u->version;D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->maxLevel->value;}
#define MINIMUM(a,b) ((a)<(b)?(a):(b))
#define MAXIMUM(a,b) ((a)>(b)?(a):(b))
__forceinline int Level(Unit*u,Skill*s){int level=0;if(u&&s){level=s->level;if(s->owner==-1)level+=sub_0000000140292180(reinterpret_cast<Unit_140292180*>(u),reinterpret_cast<Skill_140292180*>(s),0);level=MAXIMUM(level,0);return MINIMUM(level,Max(u));}return 0;}
__forceinline PetType*GetPetType(unsigned char v,int id){auto tables=GetTables(v);if(id>=0&&static_cast<unsigned long long>(id)<tables->count)return tables->petTypes+id;return nullptr;}
// Complete primary PlayerPets.cpp1197..1255 UpdatePetLimits +exact3AEE60 callback caller. Moderndynamiccounterarray replacesfixed256; float/formula level caps and deferred group trim are explicit currentlocaladaptations, all source-known APIsopaque.
// 0x00000001403640F0
void UpdatePetLimits(Game*g,Unit*u){if(!u||u->type!=0)return;auto data=u->data;if(!data||!data->pets||!u->skills)return;auto records=data->pets;auto skills=u->skills;CounterArray counters;const int zero=0;sub_00000001402BD120(&counters,static_cast<unsigned long long>(Count(g->version)),&zero);auto skill=skills->first;while(skill){auto next=skill->next;int id=skill->row->id;int level=Level(u,skill);skill=next;auto row=reinterpret_cast<SkillRow*>(sub_000000014006CD90(g->version,id));if(row&&row->petMax!=~0u&&row->petType>0&&row->petType<Count(g->version)){int maximum=sub_00000001402C1610(g->version,reinterpret_cast<Object_1402019A0*>(u),row->petMax,id,level);if(maximum<1)maximum=1;if(maximum>counters.data[static_cast<unsigned char>(row->petType)]){counters.data[static_cast<unsigned char>(row->petType)]=maximum;sub_0000000140363180(g,u,row->petType,maximum,false);}}}for(int type=0;type<Count(g->version);++type){if(counters.data[type]<=0){auto row=GetPetType(g->version,type);if(row)sub_0000000140363180(g,u,type,row->baseMax,false);}}for(int type=0;type<Count(g->version);++type)sub_0000000140362D30(g,u,reinterpret_cast<Node_140362D30*>(sub_0000000140362190(g->version,records,type)));}

// Actual source MaxLevel Unit-wrapper boundary retained as in supplied ordinaryformula3 packet; own dataset snapshot/retailassert staysinsidegetter. Array count publication occursafterbase SBOcapacity construction, beforefirstinitializedelement use.

// Non-original const-reference view of the same real max-level scalar, preserving its allocation lifetime and both MIN branch reads; no extra calls, writes, or qualifiers. Original separate localclamp restored.
