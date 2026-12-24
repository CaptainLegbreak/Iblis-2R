#include "D2Assert.h"
#include <cstring>
#include <algorithm>
struct Data {char name[61];};
struct Unit {int type;char pad[12];Data* data;};
// 0x000000014023AA50
void sub_000000014023AA50(Unit* unit,const char* name) {
 D2_ASSERT(unit);
 auto data=unit->data;
 D2_ASSERT(data);
 D2_ASSERT(unit->type==0);
 auto count=std::min<std::size_t>(60,std::strlen(name));
 std::memcpy(data->name,name,count);data->name[count]=0;
}
