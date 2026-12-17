#include "D2Assert.h"
struct Path{unsigned short reserved0,x,reserved4,y;char gap8[8];int staticX,staticY;};
struct D2UnitStrc{unsigned type;char gap4[0x34];Path*path;char gap40[0x120];D2UnitStrc*roomNext;};
struct D2ActiveRoomStrc{char prefix[0x44];int allied;char gap48[0x38];int x,y,width,height;char gap90[0x18];D2UnitStrc*first;};
void sub_00000001402AA2B0(D2UnitStrc*); // 0x00000001402AA2B0
struct Unit;
int sub_0000000140255080(Unit*); // 0x0000000140255080
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:return u->path?PathX(u->path):0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:return u->path?PathY(u->path):0;}}
inline D2UnitStrc* Next(D2UnitStrc*u){D2_ASSERT(u);return u->roomNext;}
// non-original physical list-head address view preserves the source-derived head-null assertion without extra fields.
inline D2UnitStrc** UnitList(D2ActiveRoomStrc*r){D2_ASSERT(r);return reinterpret_cast<D2UnitStrc**>(reinterpret_cast<unsigned long long>(r)+0xa8);}
inline void Push(D2UnitStrc**head,D2UnitStrc*u){D2_ASSERT(head);u->roomNext=*head;*head=u;}
// Source family UNITROOM_AddUnitToRoomEx, Codex0064C2C0/D2MOOUnitRoom.cpp19; D2R next-node assert follows visible native check.
// 0x00000001402AA0C0
int sub_00000001402AA0C0(D2UnitStrc*u,D2ActiveRoomStrc*room){D2_ASSERT(u);D2_ASSERT(room);int x=X(u);int y=Y(u);D2_ASSERT(x>=room->x&&x<room->x+room->width&&y>=room->y&&y<room->y+room->height);auto head=UnitList(room);for(auto current=*head;current;current=Next(current)){D2_ASSERT(current!=u);}Push(head,u);sub_00000001402AA2B0(u);if(u->type==0||(u->type==1&&sub_0000000140255080(reinterpret_cast<Unit*>(u))==2))++room->allied;return 1;}
