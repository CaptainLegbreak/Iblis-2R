#include "D2Assert.h"
struct Game;struct Room;struct Coord{int x,y;};struct Path{unsigned short fX,x,fY,y;char u8[8];Coord position;};struct Unit{int type;char u4[0x34];Path*path;char u40[0x88];unsigned char spark;};struct Bounds{int x,y,width,height,tileX,tileY,tileWidth,tileHeight;};struct Room{char u0[0x80];Bounds coords;};
Room* UNITS_GetRoom(Unit*); // 0x000000014027EBF0
// iblis: differs same actual gameplay Unit/Room pointer prefixes, partial names only; canonical physical pointer ABI unchanged.
Unit* AllocUnit(int,int,int,int,Game*,Room*,unsigned short,int,int,void*); // 0x00000001403767C0
// iblis: differs genuine modern ten-formal allocation ABI/modeushort established by exact FliesOnCorpse371E30, actual object layout samepointer.
inline void Coords(Unit*u,Coord*c){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:*c=u->path->position;break;default:if(auto p=u->path){c->x=p->x;c->y=p->y;}else{c->x=0;c->y=0;}}}
extern "C" void* memcpy(void*,const void*,unsigned long long);
extern "C" void* memset(void*,int,unsigned long long);
inline void RoomCoords(Room*r,Bounds*b){D2_ASSERT(b);if(!r){memset(b,0,sizeof(*b));return;}memcpy(b,&r->coords,sizeof(*b));}
inline void Spark(Unit*u){D2_ASSERT(u);u->spark=2;}
// Complete primaryObjMode2115 Trap5/7, anchored source tableD7B0.
// 0x1403E71A0
void D2GAME_OBJECTS_TrapHandler5_7(Game*game,Unit*unit){Coord c;Coords(unit,&c);Room*r=UNITS_GetRoom(unit);Unit*large=AllocUnit(2,162,c.x,c.y,game,r,1,1,0,nullptr);if(large)Spark(large);Bounds bounds;RoomCoords(r,&bounds);int x=c.x+1;if(x>=bounds.x&&x<bounds.x+bounds.width){Unit*small=AllocUnit(2,160,x,c.y,game,UNITS_GetRoom(unit),1,1,0,nullptr);Spark(small);}}
