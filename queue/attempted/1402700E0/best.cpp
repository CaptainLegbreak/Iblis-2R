#include "D2Assert.h"
// Full Items.cpp1586..1628; modern specialization embeds baseCost=10000.
struct Stat {int packed,value;};
struct StatList {char p0[0x1c];int flags;};
struct D2UnitStrc {char p0[0x88];StatList*stats;char p90[0x12d];unsigned char version;};
struct Skill {char p0[0x214];short reqLevel;char p216[0x2dc-0x216];int costMult,costAdd;char tail[8];};
static_assert(sizeof(Skill)==0x2ec,"Skills752");
struct Tables {char p0[0x11e8];Skill*skills;unsigned long long count;char p11f8[0x14f0-0x11f8];int shift,mask;};
struct D2DataTablesSlotStrc {Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
int sub_0000000140256420(StatList*,int,Stat*,int); // 0x0000000140256420
__forceinline Tables* GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].table;}
__forceinline int Copy(D2UnitStrc*u,Stat*out){D2_ASSERT(u);auto list=u->stats;if(!list||list->flags>=0)return 0;return sub_0000000140256420(list,204,out,64);}
__forceinline Skill*Record(Tables*t,int id){if(id<0||(unsigned long long)id>=t->count)return nullptr;return &t->skills[id];}
// 0x00000001402700E0
int ITEMS_CalculateAdditionalCostsForChargedSkills(D2UnitStrc*item){Stat stats[64];int count=Copy(item,stats);int cost=0;auto t=GetTables(item->version);if(count>0){int i=0;do{int layer=stats[i].packed&0xffff;int id=layer>>t->shift;int level=layer&t->mask;int max=stats[i].value>>8,current=stats[i].value&255;if(current<max){auto row=Record(t,id);if(row){int per;if((level+2*(row->reqLevel/6)+2)*10000>0xffff&&row->costMult){per=(level+2*(row->reqLevel/6)+2)*10000/1024*row->costMult;per+=row->costAdd;}else{per=row->costMult*(level+2*(row->reqLevel/6)+2)*10000/1024;per+=row->costAdd;}cost+=(max-current)*per/max;}}++i;}while(i<count);}return cost;}

