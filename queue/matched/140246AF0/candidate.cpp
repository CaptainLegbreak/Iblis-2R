// iblis: std:c++17
#include "D2Assert.h"
struct Room;
struct Path {unsigned short field0;unsigned short x;unsigned short field4;unsigned short y;char pad8[0x18];Room* room;char pad28[0x20];unsigned flags;};
struct Unit {int type;char pad[0x34];Path* path;};
void sub_0000000140244BB0(Path*,unsigned long long,Room*); // 0x0000000140244BB0
// iblis: differs this unit uses the type it needs of it
inline Path* GetPath(Unit* unit) {D2_ASSERT(unit);D2_ASSERT(unit->type!=5);return unit->path;}
// 0x0000000140246AF0
void sub_0000000140246AF0(Unit* unit,Unit* other) {
 D2_ASSERT(unit);D2_ASSERT(other);
 auto p=GetPath(unit);auto q=GetPath(other);
 if(p->x==q->x && p->y==q->y)p->flags&=~8u;else p->flags|=8u;
 if(p->room!=q->room)p->flags|=1;
 sub_0000000140244BB0(p,*reinterpret_cast<unsigned long long*>(q),q->room);
}
