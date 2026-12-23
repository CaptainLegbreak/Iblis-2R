// Non-original minimal curse event/unit/stat table views; real stat-record and setter ABIs retained.
#include <cstdint>

struct StatList;struct Unit{int type,classId;char p8[0x80];StatList* stats;char p90[0x12d];unsigned char version;};struct MonsterInfo{char p[0xc];int immune;};struct StatRecord;struct Record_1400F94C0{char p[0x144];};
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x0000000140250F10
void SetStat(Unit*,int,int,unsigned short); // 0x0000000140254410
// iblis: differs actual submitted254410 definition proves unsigned short layer; legacy declaration-only registry uses int.
struct Record_1402B5C00;
Record_1402B5C00* sub_00000001402B5C00(uint8_t nVersion, int bHigh, int nId);   // 0x00000001402B5C00
void sub_0000000140401460(void*,Unit*,Unit*); // 0x0000000140401460
__forceinline int Stat(Unit* unit,int id){auto list=unit->stats;if(!list)return 0;auto record=sub_00000001400F94C0(unit->version,id);if(!record)return 0;return GetTotal(list,id<<16,(StatRecord*)record);}
// 0x00000001403EFA90
void sub_00000001403EFA90(void* context,Unit* source,Unit* target){sub_0000000140401460(context,source,target);if(!target||target->type!=1)return;auto monster=((MonsterInfo*)sub_00000001402B5C00(target->version, target->version!=1, target->classId));if(monster&&monster->immune)return;if(!source)return;int delta=Stat(source,120);if(!delta)return;int value=Stat(target,31)+delta;if(value<0)value=0;SetStat(target,31,value,0);}


