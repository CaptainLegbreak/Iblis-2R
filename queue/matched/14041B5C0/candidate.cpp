#include "D2Assert.h"
struct Unit{char pad[0x1bd];unsigned char version;};struct StatList;
struct Record{char pad[0x74];short auraStat[6];char pad80[8];int auraCalc[6];};
struct Tables{char pad[0x1260];int statCount;};struct D2DataTablesSlotStrc{Tables* tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
void* sub_0000000140067390(unsigned char,int); // 0x0000000140067390
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Record_1400DD5D0;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x000000014020E3E0
void sub_0000000140238EB0(Unit*,const void*,int); // 0x0000000140238EB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int sub_000000014028D240(unsigned char,Unit*,int,int,int); // 0x000000014028D240
// iblis: differs actual ordinary Unit prefix projection of canonical Object_1401B5340; same unit pointer ABI established by complete SkillDruid source.
inline int StatCount(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables->statCount;}
// Full primary SkillDruid.cpp462; actual retail validates record and retains diagnostic file/line ABI.
// non-original: signed 64-bit six-element index models the observed ordinary array traversal.
// 0x000000014041B5C0
void sub_000000014041B5C0(Unit*u,StatList*list,Record*record,int skill,int level){
 if(!u)return;if(!list)return;unsigned char version=u->version;
 if(!record)record=(Record*)sub_0000000140067390(version,skill);if(!record)return;
 for(long long i=0;i<6;++i){int stat=record->auraStat[i];if(stat>=0&&stat<StatCount(version)&&sub_00000001400DD5D0(version,stat)){int value=sub_000000014028D240(version,u,record->auraCalc[i],skill,level);if(value){STATLIST_SetStatValue(version,list,stat,value,0);if(stat==68)STATLIST_SetStatValue(version,list,69,value,0);}}}
 sub_0000000140238EB0(u,"",0);
}
