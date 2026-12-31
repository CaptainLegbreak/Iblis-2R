#include "D2Assert.h"
struct D2UnitStrc;struct Object_1401B5340;
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;};
struct MissileData{unsigned short r0,r2,streamId,streamRange;char gap8[0x28];int targetX,targetY;};
struct Unit{int type,cls,id,mode;MissileData*data;char gap18[0x20];Path*path;char gap40[0xE4];unsigned flags;char gap128[4];int castId;char gap130[0x8D];unsigned char version;};
struct Record_1401B7560{char prefix[0x84];int rangeCalc;char gap88[0xB8];short missileA,missileB,missileC;char gap146[0x4A];int calc0,calc1;char gap198[0x20];int params[8];};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
// iblis: differs same actual Skills record fields range84/missile140/142/calc190/194.
int sub_0000000140180A70(Unit*,int*,int*); // 0x140180A70
// iblis: differs actual Unit prefix identity, complete source-known target position API opaque.
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x14028D240
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;unsigned unused48,unused4C;int frame,activate,attack,range,light;char gap64[4];int castId;char gap6C[4];int initializer,initArg;char payload78[0x20];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual standard spawn descriptor");
void*MISSILE_CreateClientMissile(D2MissileStrc*,int); // 0x140110210
// Known modern local CreateClientMissile API, observed second zero input preserved.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int Evaluate(unsigned char v,Unit*u,int calc,int id,int level){return sub_000000014028D240(v,reinterpret_cast<Object_1401B5340*>(u),calc,id,level);}
__forceinline int PathX(Path*p){D2_ASSERT(p);return p->x;}
__forceinline int PathY(Path*p){D2_ASSERT(p);return p->y;}
__forceinline int X(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return PathX(u->path);return 0;} }
__forceinline int Y(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;} }
struct Tables{char gap[0x1128];int missiles;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141D259C0
// iblis: differs actual16B slots/missileCount1160.
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->missiles;}
struct Unit_14006C8A0;struct Room_14006C8A0;
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
int sub_00000001401B4790(Unit*,int); // 0x1401B4790
inline int Type(Unit*u){if(!u)return 6;return u->type;}
inline unsigned Guid(Unit*u){if(!u)return ~0u;return static_cast<unsigned>(u->id);}
inline int*TargetXValue(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetX;}
inline int*TargetYValue(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetY;}
inline void TargetX(Unit*u,int v){auto p=TargetXValue(u);if(p)*p=v;}
inline void TargetY(Unit*u,int v){auto p=TargetYValue(u);if(p)*p=v;}
struct Linked_140067150{char gap[4];unsigned char flags[4];};
Linked_140067150*sub_0000000140067150(unsigned char,int); // 0x140067150
// iblis: differs source-known byte4..7 flag group, softmonster flagbyte5/bit4 and missile variant bits3/2.
struct Coord{int x,y;};struct Room;
Room*UNITS_GetRoom(Unit*); // 0x140237CA0
// iblis: differs same actual Unit/Room pointer identities.
Room*COLLISION_GetRoomBySubTileCoordinates(Room*,int,int); // 0x140255D60
// noalias: the link had this function's body and knew what it can touch
__declspec(noalias) Room*COLLISION_GetFreeCoordinatesImpl(Room*,Coord*,Coord*,int,unsigned,unsigned,int,int,int); // 0x140265040
// Full source Collision free-coordinate core/current9args role, masks1000/bothfields and neighbor/max50/increment1 retained; API opaque.
__forceinline int Soft(Unit*u){if(!u||u->type!=1)return 0;auto r=sub_0000000140067150(u->version,u->cls);if(!r)return 0;return r->flags[1]&0x10;}
// Complete primary Skills.cpp2577, validatedDo41, actual current known9-slot collision API.
// 0x14018DA90
int sub_000000014018DA90(Unit*u,int id,int level){auto version=Version(u);auto row=sub_0000000140067390(version,id);if(!row)return 0;auto target=reinterpret_cast<Unit*>(sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(u)));if(!target||!Soft(target))return 0;if(u)u->flags|=0x40;Coord c={X(target),Y(target)};const int x=c.x,y=c.y;auto room=UNITS_GetRoom(target);if(!room)return 0;room=COLLISION_GetRoomBySubTileCoordinates(room,x,y);if(!room)return 0;if(!COLLISION_GetFreeCoordinatesImpl(room,&c,nullptr,2,0x1000,0x1000,1,50,1))return 0;if(target->type!=1)return 0;int missile=row->missileA;auto record=sub_0000000140067150(version,target->cls);if(!record)return 0;if(record->flags[1]&8)missile=row->missileC;else if(record->flags[1]&4)missile=row->missileB;if(missile<0||missile>=Count(version))return 0;D2MissileStrc p={};p.flags=0x2001;p.owner=reinterpret_cast<D2UnitStrc*>(u);p.skill=id;p.missile=missile;p.level=level;p.x=c.x;p.y=c.y;MISSILE_CreateClientMissile(&p,0);p.missile=0x73;MISSILE_CreateClientMissile(&p,0);return 1;}

