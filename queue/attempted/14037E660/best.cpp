#include "D2Assert.h"
extern "C" void*memset(void*,int,unsigned long long);
struct Seed{unsigned low,high;};struct ItemData{int quality;Seed seed;};
struct StatList{char pad0[0x1C];int flags,state;char pad24[0x44];StatList*next;char pad70[0x60];StatList*first;};
struct Unit{int type,classId,id;char padC[4];ItemData*data;char pad18[0x70];StatList*stats;};
struct Game{char pad[0x106];unsigned char version;};
struct SkillRow{short id;char pad2[0x36];short itemType;char pad3A[0x1DA];short requiredLevel;char pad216[0xD6];};
static_assert(sizeof(SkillRow)==0x2EC,"actual source skill row stride");
struct Tables{char pad[0x11E8];SkillRow*skills;unsigned long long count;};struct TableSlot{Tables*data;void*unused;};
extern TableSlot g_aDataTables[4]; // 0x0000000141D259C0
struct Vec{int*data;unsigned long long size,capacity;int inlineData[7];};
static_assert(sizeof(Vec)==0x38,"four-byte elements proven by Reserve and six-array stride");
// iblis: differs true integer SmallVec56 view, same independentlymatched constructorprefix/return ABI.
Vec*Init(Vec*); // 0x0000000140382760
// iblis: differs actual four-byte element container prefix, full2 reserve inputs retained.
void Reserve(Vec*,unsigned long long); // 0x00000001400D60E0
// iblis: differs actualsame3-field bufferprefix of liveSmallVec, full1 input retained.
void Free(Vec*); // 0x00000001400E8170
Seed*GetSeed(Unit*); // 0x0000000140227100
int Quality(Unit*); // 0x0000000140227120
unsigned short Format(Unit*); // 0x000000014022EFB0
int IsType(Unit*,int); // 0x000000014022CD00
StatList*AllocState(unsigned,unsigned,int,unsigned); // 0x000000014020D7D0
void Post(Unit*,StatList*,int); // 0x000000014020DFF0
void STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x000000014020E3E0
inline unsigned Random(Seed*s){unsigned long long n=s->high+0x6AC690C5ull*s->low;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return(unsigned)n;}
inline unsigned Limited(Seed*s,int maximum){if(maximum<=0)return 0;if((maximum-1)&maximum)return Random(s)%(unsigned)maximum;return Random(s)&(maximum-1);}
inline Seed*ItemSeed(Unit*u){if(u&&u->type==4&&u->data)return&u->data->seed;return nullptr;}
__forceinline SkillRow*Skill(unsigned char version,int id){D2_ASSERT(version>=1&&version<=3);if(id<0)return nullptr;auto tables=g_aDataTables[version].data;if((unsigned long long)id>=tables->count)return nullptr;return&tables->skills[id];}
inline void Push(Vec*v,const int&value){
 // Actual source-container self-alias handling, expressed as defined integer address difference rather than subtracting unrelated C++ pointers.
 const unsigned long long index=(unsigned long long)((long long)((unsigned long long)&value-(unsigned long long)v->data)>>2);const int saved=value;
 if(v->size==(v->capacity&0x7FFFFFFFFFFFFFFFull))Reserve(v,(v->capacity&0x7FFFFFFFFFFFFFFFull)+1);
 if(index<v->size)v->data[v->size]=v->data[index];else v->data[v->size]=saved;++v->size;
}
struct Buckets{Vec array[6];bool built;Buckets():built(false){}void Build(){memset(array,0,sizeof(array));for(int i=0;i<6;++i)Init(&array[i]);built=true;}~Buckets(){if(built)for(int i=6;i>0;--i)Free(&array[i-1]);}};
inline StatList*FindState(Unit*u){D2_ASSERT(u);auto list=u->stats;if(!list||list->flags>=0)return nullptr;for(auto state=list->first;state;state=state->next)if(state->state==0&&(state->flags&0x40))return state;return nullptr;}
// Complete primary ItemsMagic.cpp366..486 and independently exact3CAC70 SIX-input caller. Modernversion3 uses six initialized dynamically-growing7-inline-int buckets, boundedreq-level switch role recovered from owned30-entry switch window; no callbacks/table discovery. All APIs remain opaque knownordinary; no protected/wire/loaderbody. Correct live-array stride56 rather than old ctor-only oversized view.
// 0x000000014037E660
void ITEMS_AssignModernStaffMods(Game*g,Unit*item,int itemLevel,int firstSkill,int classCount,int dropLevel){
 int chosen[3]={-1,-1,-1};int roll=dropLevel+Random(ItemSeed(item))%100;long long count=0;if(roll>90)count=3;else if(roll>70)count=2;else if(roll>30||dropLevel)count=1;else return;
 int base=1;if(itemLevel>36&&Format(item)>=100)base=5;else if(itemLevel>24)base=4;else if(itemLevel>18)base=3;else if(itemLevel>11)base=2;
 for(long long j=0;j<count;++j){roll=Random(GetSeed(item))%100;int layer;if(roll>80)layer=base+1;else if(roll>30)layer=base;else if(roll>10)layer=base-1;else layer=base-2;if(layer<1)layer=1;if(Quality(item)==1&&layer>=4)layer=4;
  Buckets buckets;
  if(g->version==3){buckets.Build();for(int id=firstSkill,end=(int)((unsigned)firstSkill+(unsigned)classCount);id<end;id=(int)((unsigned)id+1u)){auto row=Skill(g->version,id);if(!row)return;int skillId=row->id;switch(row->requiredLevel){case 1:Push(&buckets.array[0],skillId);break;case 6:Push(&buckets.array[1],skillId);break;case 12:Push(&buckets.array[2],skillId);break;case 18:Push(&buckets.array[3],skillId);break;case 24:Push(&buckets.array[4],skillId);break;case 30:Push(&buckets.array[5],skillId);break;default:break;}}}
  int id=firstSkill,tries=6;bool empty=false;
  do{if(g->version==3){if(!buckets.built){empty=true;break;}auto bucket=&buckets.array[layer-1];if(!bucket->size){empty=true;break;}id=bucket->data[Limited(GetSeed(item),(int)bucket->size)];}
   else id=(int)(Random(GetSeed(item))%5+5u*(unsigned)(layer-1)+(unsigned)firstSkill);
   auto row=Skill(g->version,id);if(!row||row->itemType<=0||IsType(item,row->itemType)){if(id!=chosen[0]&&id!=chosen[1]&&id!=chosen[2]){chosen[j]=id;break;}}
   --tries;
  }while(tries>0);
  if(empty||!tries)continue;
  int value=1;if(Format(item)<100||Quality(item)!=1){roll=dropLevel/2+Random(GetSeed(item))%100;if(roll>=90)value=3;else if(roll>=60)value=2;}
  auto state=FindState(item);if(!state){state=AllocState(0x40,0,4,(unsigned)item->id);Post(item,state,1);}if(state)STATLIST_SetStatValue(g->version,state,0x6B,value,(unsigned short)id);
 }
}
