#include "D2Assert.h"
struct Unit{char pad[0x1bd];unsigned char version;};struct StatList;
struct Record{char pad[0x74];short auraStat[6];char pad80[8];int auraCalc[6];};
struct Tables{char pad[0x1298];int statCount;};struct D2DataTablesSlotStrc{Tables* tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
extern const char g_00000001415F6C40[]; // 0x00000001415F6C40
void* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254220
void sub_000000014027FE50(Unit*,const void*,int); // 0x000000014027FE50
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int sub_00000001402C1610(unsigned char,Unit*,int,int,int); // 0x00000001402C1610
// iblis: differs actual ordinary Unit prefix projection of canonical Object_1402019A0; same unit pointer ABI established by complete SkillDruid source.
inline int StatCount(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables->statCount;}
// Full primary SkillDruid.cpp462; actual retail validates record and retains diagnostic file/line ABI.
// non-original: signed 64-bit six-element index models the observed ordinary array traversal.
// 0x0000000140466D20
void sub_0000000140466D20(Unit*u,StatList*list,Record*record,int skill,int level){
 if(!u)return;if(!list)return;unsigned char version=u->version;
 if(!record)record=(Record*)sub_000000014006CD90(version,skill);if(!record)return;
 for(long long i=0;i<6;++i){int stat=record->auraStat[i];if(stat>=0&&stat<StatCount(version)&&sub_00000001400F94C0(version,stat)){int value=sub_00000001402C1610(version,u,record->auraCalc[i],skill,level);if(value){STATLIST_SetStatValue(version,list,stat,value,0);if(stat==68)STATLIST_SetStatValue(version,list,69,value,0);}}}
 sub_000000014027FE50(u,g_00000001415F6C40,0);
}
