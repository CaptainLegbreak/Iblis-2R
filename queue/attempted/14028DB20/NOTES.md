
## 2r-lanes0709-esk (esk), 2026-12-16 21:07:12

Raw261 normalized233 vs229. Four message LEA setups dropped. Original other-null branch is short, candidate raw branch is near (assert setup lengths push distance above127); after28B deletion it should be within short range, likely4B contraction normalizer gap. Separate p/q path-load instruction order also differs: target loads p before asserting other type, candidate p after. Inline GetPath with type assertion, extra null assertion (optimized), C++17 inert. Full packed qfirst8B passed as proven64-bit coordinate argument; no invented memory aliases for steering.

```cpp
// iblis: std:c++17
#include "D2Assert.h"
struct Room;
struct Path {unsigned short field0;unsigned short x;unsigned short field4;unsigned short y;char pad8[0x18];Room* room;char pad28[0x20];unsigned flags;};
struct Unit {int type;char pad[0x34];Path* path;};
void sub_000000014028BBE0(Path*,unsigned long long,Room*); // 0x000000014028BBE0
inline Path* GetPath(Unit* unit) {D2_ASSERT(unit);D2_ASSERT(unit->type!=5);return unit->path;}
// 0x000000014028DB20
void sub_000000014028DB20(Unit* unit,Unit* other) {
 D2_ASSERT(unit);D2_ASSERT(other);
 auto p=GetPath(unit);auto q=GetPath(other);
 if(p->x==q->x && p->y==q->y)p->flags&=~8u;else p->flags|=8u;
 if(p->room!=q->room)p->flags|=1;
 sub_000000014028BBE0(p,*reinterpret_cast<unsigned long long*>(q),q->room);
}

```
