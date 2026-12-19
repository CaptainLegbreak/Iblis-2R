#include "D2Assert.h"
#include <cstdint>
struct Unit{int type;unsigned id;char pad[0x1bd-8];unsigned char version;};struct Record_14025BCE0{char pad[0x10f];unsigned char min,max,range,rangeMax,twoMin,twoMax;};
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
void sub_0000000140254410(Unit*,int,int,unsigned short); // 0x0000000140254410
// iblis: differs Copied actual submitted254410 definition with unsigned-short layer; all layer arguments here are zero.
// 0x0000000140327C90
void sub_0000000140327C90(Unit*unit){
// Non-original null-pointer integer carrier preserves the observed zero-version path without a separate byte clear.
unsigned long long version=reinterpret_cast<std::uintptr_t>(unit);unsigned id;if(!unit)id=~0u;else{id=unit->id;version=unit->version;}auto record=sub_000000014025BCE0(version,id);D2_ASSERT(record);if(record->max)sub_0000000140254410(unit,22,record->max,0);if(record->min)sub_0000000140254410(unit,21,record->min,0);if(record->twoMin)sub_0000000140254410(unit,23,record->twoMin,0);if(record->twoMax)sub_0000000140254410(unit,24,record->twoMax,0);if(record->rangeMax){sub_0000000140254410(unit,159,record->range,0);sub_0000000140254410(unit,160,record->rangeMax,0);}}
