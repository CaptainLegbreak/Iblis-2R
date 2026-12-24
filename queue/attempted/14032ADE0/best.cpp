#include "D2Assert.h"
// Full Items.cpp1536..1695 base-stat component. Matched32B680 implements
// the remaining quality-assignment tail separately; matched1D3670 confirms
// dataset/item/null-third interface. No invented fourth unused formal.
struct Data{unsigned quality;char p4[0x5A];unsigned char varGfx;};
struct Seed{unsigned low,high;};
struct Unit{int type,cls,id,mode;Data*data;char p18[0x10];Seed seed;char p30[0x18D];unsigned char version;};
struct Drop{char prefix[0x18];int level;char p1C[0x48];int quantity;};
struct Record{char p0[0xE0];int speed;char pE4[8];int minStack;char pF0[4];int spawnStack;char pF8[0x28];unsigned char block,durability;char p122[0xC];short itemType;char p130[0x12];unsigned char stackable;char tail[0x7D];};
struct ItemType{char prefix[0xE];short quiver;};
Record*GetRecord(unsigned char,unsigned); // 0x000000014025BCE0
ItemType*GetTypeRecord(unsigned char,int); // 0x000000014026DAD0
int ItemTypeOf(Unit*); // 0x000000014026E6D0
int MaxStack(Unit*); // 0x00000001402726B0
int MinStack(Unit*); // 0x00000001402727B0
int IsA(Unit*,int); // 0x0000000140273980
unsigned char VarCount(Unit*); // 0x000000014026E410
void SetStat(Unit*,int,int,unsigned short); // 0x0000000140254410
int GoldLimit(Unit*); // 0x0000000140283BB0
void Elixir(Unit*); // 0x00000001402D0F40
void Armor(Unit*); // 0x0000000140327B80
void Weapon(Unit*); // 0x0000000140327C90
__forceinline unsigned long long Random(Seed*s){unsigned long long n=s->high+0x6AC690C5ull*s->low;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return n;}
__forceinline int Limited(Seed*s,int max){if(max<=0)return 0;unsigned n=(unsigned)Random(s);if((max-1)&max)return n%(unsigned)max;return n&(max-1);}
__forceinline int Roll(Unit*u,int max){D2_ASSERT(u);return Limited(&u->seed,max);}
__forceinline int ClassId(Unit*u){if(!u)return-1;return u->cls;}
__forceinline int Quiver(Unit*u){if(u&&u->type==4){auto r=GetRecord(u->version,u->cls);auto t=GetTypeRecord(u->version,r?r->itemType:-1);if(t)return t->quiver;}return 0;}
__forceinline int Stackable(Unit*u){if(u&&u->type==4){auto r=GetRecord(u->version,u->cls);D2_ASSERT(r);return r->stackable;}return 0;}
__forceinline int MinStackInline(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type==4);auto r=GetRecord(u->version,u->cls);D2_ASSERT(r);return r->minStack;}
__forceinline int SpawnStack(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type==4);auto r=GetRecord(u->version,u->cls);D2_ASSERT(r);return r->spawnStack;}
__forceinline int Magic(Unit*u){if(u&&u->type==4&&u->data)return u->data->quality>=4&&u->data->quality<=9;return 0;}
__forceinline void Gold(Unit*u,int value){if(!u)return;if(value<0){SetStat(u,14,0,0);return;}if(u->type==0&&value>GoldLimit(u)){SetStat(u,14,0,0);return;}SetStat(u,14,value,0);}
__forceinline void RollVar(Unit*u){if(VarCount(u)){unsigned char index=(unsigned char)Roll(u,VarCount(u));if(u&&u->type==4&&u->data)u->data->varGfx=index;}}
// Modern DWORD speed negation and scalar additions use defined32bit wrap.
// Current three-input extracted base initializer; actual third pointer consumed.
// All pointer/scalar roles independently bound by complete source and callers.
// 0x000000014032ADE0
void InitItemBaseStats(unsigned char version,Unit*item,Drop*drop){
 if(ItemTypeOf(item)==4){int quantity=1;if(drop){int level=drop->level;quantity=(int)((unsigned)Roll(item,(int)(5u*(unsigned)level))+(unsigned)level);if(quantity<=0)quantity=1;if(drop->quantity>0)quantity=drop->quantity;}Gold(item,quantity);}
 else if(Quiver(item)){int minimum=MinStack(item);int quantity=(int)((unsigned)minimum+(unsigned)Limited(&item->seed,(int)((unsigned)MaxStack(item)-(unsigned)minimum)));if(quantity<1)quantity=1;if(drop&&drop->quantity>0)quantity=drop->quantity;SetStat(item,70,quantity,0);}
 else {auto row=GetRecord(version,ClassId(item));D2_ASSERT(row);
  if(IsA(item,50)){SetStat(item,20,row->block,0);SetStat(item,67,(int)(0u-(unsigned)row->speed),0);unsigned maximum=row->durability,half=maximum>>1;unsigned value=(unsigned)Roll(item,half)+half;if(value>=255)value=255;SetStat(item,72,value,0);SetStat(item,73,maximum>=255?255:maximum,0);Armor(item);}
  else if(IsA(item,45)){if(Stackable(item)){int minimum=MinStackInline(item);int maximum=MaxStack(item);unsigned quantity=(unsigned)Roll(item,(int)((unsigned)maximum-(unsigned)minimum))+(unsigned)minimum;if(drop&&drop->quantity>0)quantity=drop->quantity;if(quantity<1)quantity=1;if(Magic(item))quantity=1;SetStat(item,70,quantity,0);}unsigned durability=row->durability;unsigned value=(unsigned)Roll(item,durability>>1)+(durability>>1);SetStat(item,72,value<255?value:255,0);SetStat(item,73,durability<255?durability:255,0);Weapon(item);SetStat(item,68,(int)(0u-(unsigned)row->speed),0);}
  else {if(Stackable(item)){int minimum=MinStackInline(item),maximum=MaxStack(item),spawn=SpawnStack(item);if(spawn<minimum||!spawn)spawn=minimum>maximum?minimum:maximum;unsigned quantity=(unsigned)Roll(item,(int)((unsigned)spawn-(unsigned)minimum))+(unsigned)minimum;if(drop&&drop->quantity>0)quantity=drop->quantity;if(Magic(item)||quantity<1)quantity=1;SetStat(item,70,quantity,0);}if(ItemTypeOf(item)==11)Elixir(item);}
 }
 RollVar(item);
}
