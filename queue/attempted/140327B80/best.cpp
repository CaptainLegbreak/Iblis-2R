#include "D2Assert.h"
struct Seed{unsigned low,high;};struct Unit{int type;unsigned id;char pad8[0x20];Seed seed;char pad30[0x18d];unsigned char version;};struct Record_14025BCE0{char pad[0xd4];int min,max;};
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
void sub_0000000140254410(Unit*,int,int,unsigned short); // 0x0000000140254410
inline unsigned long long Roll(Seed*s){unsigned long long value=s->high+0x6ac690c5ull*s->low;s->high=unsigned(value>>32);s->low=unsigned(value);return value;}inline unsigned Limited(Unit*unit,int max){D2_ASSERT(unit);Seed*s=&unit->seed;if(max<=0)return 0;unsigned mask=max-1;if(max&mask)return unsigned(Roll(s))%max;return unsigned(Roll(s))&mask;}
// Codex Items.cpp ITEMS_RollArmorClass00556360 and SEED_RollInRange source confirm offset/range helper structure.
inline unsigned Range(Unit*unit,unsigned offset,int count){return offset+Limited(unit,count);}
// 0x0000000140327B80
void sub_0000000140327B80(Unit*unit){auto record=sub_000000014025BCE0(unit?unit->version:0,unit?unit->id:~0u);D2_ASSERT(record);unsigned max=record->max,min=record->min;unsigned value=Range(unit,min,max-min+1);D2_ASSERT(value<=static_cast<unsigned>(max));sub_0000000140254410(unit,31,value,0);}
