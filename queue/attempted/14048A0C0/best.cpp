#include "D2Assert.h"
#include <algorithm>
struct Unit48A0C0{char p0[0x1BD];unsigned char version;};
struct Skill48A0C0{char p0[0x38];int level;char p3C[8];int owner;};
struct Table48A0C0{char p0[0x1500];int* limit;};
struct D2DataTablesSlotStrc{Table48A0C0* data;void* unused;};
extern D2DataTablesSlotStrc g_0000000141E14C40[4]; // 0x0000000141E14C40
int sub_0000000140292180(Unit48A0C0*,Skill48A0C0*,int); // 0x0000000140292180
struct Value48A0C0{char p0[0x4C];int value;};
// 0x000000014048A0C0
int sub_000000014048A0C0(void* context,Unit48A0C0* unit,Skill48A0C0* skill,Value48A0C0** value){int level=1;if(unit){if(skill){level=skill->level;if(skill->owner==-1)level+=sub_0000000140292180(unit,skill,0);auto version=unit->version;D2_ASSERT(version>=1&&version<=3);level=std::max(0,level);/* Non-original volatile bound view retains the observed comparison read and conditional replacement read. */ volatile int* limit=g_0000000141E14C40[version].data->limit;if(level>=*limit)level=*limit;}else level=0;}return std::max(1,(*value)->value/3+level/2);}

