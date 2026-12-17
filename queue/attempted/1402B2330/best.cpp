#include "D2Assert.h"
struct Seed{unsigned low,high;};struct Unit{char pad[0x28];Seed seed;};struct Array{unsigned short*data;unsigned long long size;unsigned long long capacity;};struct Tables{char pad[0x1988];Array arrays[1];};struct Entry{Tables*table;void*other;};extern Entry g_0000000141E14C40[]; // 0x0000000141E14C40
inline unsigned long long Roll(Seed*s){unsigned long long value=s->high+0x6ac690c5ll*s->low;s->high=unsigned(value>>32);s->low=unsigned(value);return value;}
inline unsigned Limited(Seed*s,int max){if(max<=0)return 0;if(max&(max-1))return unsigned(Roll(s))%max;return unsigned(Roll(s))&(max-1);}
// 0x00000001402B2330
unsigned short sub_00000001402B2330(unsigned char version,Unit*unit,int index){unsigned short result=0;if(unit){D2_ASSERT(version>=1&&version<=3);auto&array=g_0000000141E14C40[version].table->arrays[index];if(array.size){auto value=array.data[Limited(&unit->seed,int(array.size))];if(value)return value;}}return result;}
