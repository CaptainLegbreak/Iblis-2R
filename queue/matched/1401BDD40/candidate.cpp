#include "D2Assert.h"
struct Object_1401B5340;
int sub_000000014018D3F0(Object_1401B5340*,int,int); // 0x000000014018D3F0
struct Registry_140244490;
Registry_140244490* Events();   // 0x0000000140244490
struct Packet{Object_1401B5340* unit;int id,roll,unknown;bool enabled;};
void Notify(char*,const Packet*); // 0x000000014006E4A0
// iblis: differs actual observed24B event tuple passed by address; legacy constbool* declaration only describes its opaque argument carrier.
struct Seed{unsigned low,high;};
// 0x00000001401BDD40
int sub_00000001401BDD40(Object_1401B5340* unit,int id,int extra){{Packet packet;packet.unknown=-1;packet.unit=unit;packet.id=id;D2_ASSERT(unit);auto seed=reinterpret_cast<Seed*>(reinterpret_cast<char*>(unit)+0x28);unsigned long long value=static_cast<unsigned long long>(seed->low)*0x6AC690C5ull+seed->high;packet.enabled=true;seed->low=static_cast<unsigned>(value);seed->high=static_cast<unsigned>(value>>32);packet.roll=static_cast<unsigned>(value)&1;auto manager=((char*)Events());Notify(manager+0x288,&packet);}return sub_000000014018D3F0(unit,id,extra);}

