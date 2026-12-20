// iblis: std:c++17
#include "D2Assert.h"
struct D2GameStrc;struct D2ActiveRoomStrc;struct Point{int x,y;};struct Path{unsigned short ox,x,oy,y;};struct StaticPath{char a[16];Point pos;};struct D2UnitStrc{unsigned type;char a4[0x34];union{Path*path;StaticPath*staticPath;};};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
void FreeSpot(D2ActiveRoomStrc*,Point*,int,unsigned short,D2ActiveRoomStrc**); // 0x00000001402AD9B0
struct SpawnArgs_140430680{D2GameStrc*game;D2ActiveRoomStrc*room;void*owner;int id,mode,zero,x,y,maxSearch;short flags;unsigned short u32;unsigned u34;void*extra=nullptr;};
void* sub_000000014042FF30(SpawnArgs_140430680*); // 0x000000014042FF30
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}
inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline void Coords(D2UnitStrc*u,Point*p){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:p->x=u->staticPath->pos.x;p->y=u->staticPath->pos.y;return;}if(u->path){p->x=PathX(u->path);p->y=PathY(u->path);}else{p->x=0;p->y=0;}}
inline void* Spawn(D2GameStrc*g,D2ActiveRoomStrc*r,int x,int y,short id,int mode,int rings,short flags){SpawnArgs_140430680 a;a.zero=0;a.id=id;a.mode=mode;a.room=r;a.game=g;a.maxSearch=rings;a.owner=nullptr;a.flags=flags;a.x=x;a.y=y;return sub_000000014042FF30(&a);}
inline void* SpawnAt(D2GameStrc*g,D2ActiveRoomStrc*r,int x,int y,short id,int mode,short flags){SpawnArgs_140430680 a;a.zero=0;a.id=id;a.mode=mode;a.room=r;a.game=g;a.owner=nullptr;a.maxSearch=-1;a.flags=flags;a.x=x;a.y=y;return sub_000000014042FF30(&a);}
// Complete primary ObjMode.cpp2129 OBJMODE_SpawnTrapMonster, MonsterSpawn.cpp296/315 wrappers, actual64B record established matched430680 and source43F0B0.
// Exact trap callbacks3E74D0/E0/F0/7500 independently corroborate all four monster IDs. Modern third input signed16 view follows the current narrowing before both real record constructions; source API remains three slots.
// Return int canonical exact wrappers: low32 view of ordinary created-unit pointer, ignored by all trap callback consumers; classic antecedent returned void.
// 0x00000001403E7350
int sub_00000001403E7350(D2GameStrc*g,D2UnitStrc*u,int monsterId){Point p;Coords(u,&p);const short id=static_cast<short>(monsterId);auto spawned=SpawnAt(g,UNITS_GetRoom(u),p.x,p.y,id,1,136);if(spawned)return static_cast<int>(reinterpret_cast<unsigned long long>(spawned));D2ActiveRoomStrc*room;FreeSpot(UNITS_GetRoom(u),&p,0,0x3F11,&room);if(room)return static_cast<int>(reinterpret_cast<unsigned long long>(Spawn(g,room,p.x,p.y,id,1,3,8)));return 0;}
