#include "D2Assert.h"
// Full primary Client/UNIT/Missile.cpp4817 +CLIENTS coordinate accessors, no unitassert in those getters.
struct Path{unsigned short reserved0,x,reserved4,y;char gap8[8];int staticX,staticY;};
struct Unit{unsigned type;char gap4[0x34];Path*path;char gap40[0x17D];unsigned char version;};
struct Record_1401B7560{char prefix[0x84];int auraRange;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
// Canonical existing opaque API; returned-prefix Unit identity independently verified1B7730.
int sub_0000000140076D10(Unit*,Unit*,int); // 0x140076D10
// Source-known ordinary hostility API, modern third sentinel-1 retained, all downstream APIs opaque.
struct Level{char prefix[0x1F8];int id;};struct DrlgRoom{char prefix[0x90];Level*level;};struct D2ActiveRoomStrc{char prefix[0x18];DrlgRoom*drlg;};
D2ActiveRoomStrc*UNITS_GetRoom(Unit*); // 0x14027EBF0
// iblis: differs same actual Unit identity.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int PathX(Path*p){D2_ASSERT(p);return p->x;} inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return PathX(u->path);return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return PathY(u->path);return 0;}}
inline int Distance(int x1,int y1,int x2,int y2){int x=x2-x1,y=y2-y1;return x*x+y*y;}
inline int Town(D2ActiveRoomStrc*r){if(r){switch(r->drlg->level->id){case 1:case 40:case 75:case 103:case 109:return 1;}}return 0;}
// 0x1401C0200
int sub_00000001401C0200(Unit*u,int id,int level){auto version=Version(u);auto record=sub_000000014006CD90(version,id);if(!record)return 0;auto target=reinterpret_cast<Unit*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));if(!target)return 0;int range=sub_00000001402C1610(version,reinterpret_cast<Object_1402019A0*>(u),record->auraRange,id,level);range*=range;if(Distance(X(u),Y(u),X(target),Y(target))>range)return 0;switch(target->type){case 0:case 1:{auto room=UNITS_GetRoom(u);if(!room||Town(room))return 0;room=UNITS_GetRoom(target);if(!room||Town(room))return 0;if(!sub_0000000140076D10(u,target,-1))return 0;break;}}return 1;}

