#include "D2Assert.h"
struct Stats{char p0[0x1C];int flags;};
struct Unit{char p0[0x88];Stats*stats;char p90[0x12D];unsigned char version;};
struct Stat{unsigned short layer,id;int value;};
struct SkillRow{char p0[0x2DC];int costMult,costAdd;char p2E4[8];};
static_assert(sizeof(SkillRow)==0x2EC,"actual skill row");
struct Tables{char p0[0x11E8];SkillRow*skills;unsigned long long count;};
struct Slot{Tables*tables;void*unused;};
extern Slot g_aDataTables[4]; // 0x0000000141D259C0
int sub_000000014022BBD0(Unit*); // 0x000000014022BBD0
int sub_000000014020FC60(Stats*,int,Stat*,int); // 0x000000014020FC60
// CopyStats244 full exact source bounds output by supplied maximum64; only initialized returned entries are consumed.
__forceinline Tables*GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables;}
__forceinline SkillRow*Skill(unsigned char version,int id){auto table=GetTables(version);if(id>=0&&(unsigned long long)id<table->count)return &table->skills[id];return nullptr;}
inline int Copy(Unit*u,Stat*values){D2_ASSERT(u);auto stats=u->stats;if(stats&&stats->flags<0)return sub_000000014020FC60(stats,107,values,64);return 0;}
// Complete Items.cpp5670..5707 CalculateAdditionalCostsForItemSkill, modern actual no-staffmods value8 from matched2728E0. No pricing input or overflow/divisor behavior changed.
// 0x0000000140229060
void sub_0000000140229060(Unit*item,int*sell,int*buy,int*repair,unsigned divisor){Stat values[64];if(sub_000000014022BBD0(item)!=8){unsigned sellExtra=0,buyExtra=0,repairExtra=0;int count=Copy(item,values);
 if(count>0){unsigned char version=item->version;for(int i=0;i<count;++i){int value=values[i].value;auto row=Skill(version,values[i].layer);if(row){int factor=2*value-1;if(*sell>65535&&row->costMult){sellExtra+=factor*(row->costAdd+*sell*(row->costMult/1024));buyExtra+=factor*(row->costAdd+*buy*(row->costMult/4096));repairExtra+=factor*(row->costAdd+*repair*(row->costMult/1024));}else{sellExtra+=factor*(row->costAdd+row->costMult**sell/1024);buyExtra+=factor*(row->costAdd+row->costMult**buy/4096);repairExtra+=factor*(row->costAdd+row->costMult**repair/1024);}}}}
 *sell+=sellExtra/divisor;*buy+=buyExtra/divisor;*repair+=repairExtra/divisor;
}}
