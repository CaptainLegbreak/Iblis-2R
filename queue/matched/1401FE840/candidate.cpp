#include "D2Assert.h"
struct Object_1402019A0;
int sub_00000001401CF860(Object_1402019A0*,int,int); // 0x00000001401CF860
char* sub_000000014028B4C0(); // 0x000000014028B4C0
struct Packet{Object_1402019A0* unit;int id,roll,unknown;bool enabled;};
void sub_00000001400780C0(char*,const Packet*); // 0x00000001400780C0
// iblis: differs actual observed24B event tuple passed by address; legacy constbool* declaration only describes its opaque argument carrier.
struct Seed{unsigned low,high;};
// 0x00000001401FE840
int sub_00000001401FE840(Object_1402019A0* unit,int id,int extra){{Packet packet;packet.unknown=-1;packet.unit=unit;packet.id=id;D2_ASSERT(unit);auto seed=reinterpret_cast<Seed*>(reinterpret_cast<char*>(unit)+0x28);unsigned long long value=static_cast<unsigned long long>(seed->low)*0x6AC690C5ull+seed->high;packet.enabled=true;seed->low=static_cast<unsigned>(value);seed->high=static_cast<unsigned>(value>>32);packet.roll=static_cast<unsigned>(value)&1;auto manager=sub_000000014028B4C0();sub_00000001400780C0(manager+0x288,&packet);}return sub_00000001401CF860(unit,id,extra);}

