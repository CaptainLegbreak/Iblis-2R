#include "D2Assert.h"
#include <cstdint>
struct Unit{int type;unsigned id;char pad[0x1bd-8];unsigned char version;};struct Record_140214DE0{char pad[0x10f];unsigned char min,max,range,rangeMax,twoMin,twoMax;};
Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned); // 0x0000000140214DE0
void SetStat(Unit* p,int stat,int value,unsigned short layer);   // 0x000000014020E5D0
// 0x00000001402DE7A0
void sub_00000001402DE7A0(Unit*unit){
// Non-original null-pointer integer carrier preserves the observed zero-version path without a separate byte clear.
unsigned long long version=reinterpret_cast<std::uintptr_t>(unit);unsigned id;if(!unit)id=~0u;else{id=unit->id;version=unit->version;}auto record=sub_0000000140214DE0(version,id);D2_ASSERT(record);if(record->max)SetStat(unit, 22, record->max, 0);if(record->min)SetStat(unit, 21, record->min, 0);if(record->twoMin)SetStat(unit, 23, record->twoMin, 0);if(record->twoMax)SetStat(unit, 24, record->twoMax, 0);if(record->rangeMax){SetStat(unit, 159, record->range, 0);SetStat(unit, 160, record->rangeMax, 0);}}
