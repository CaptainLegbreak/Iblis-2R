// Source-led object43 Duriel portal: full primary ObjMode.cpp3293; current fixes destination73.
// Real collision wrapper Collisn.cpp1565 supplies full nine ordinary Impl arguments.
#include "D2Assert.h"
struct Room;struct Act;
struct ObjectData{char u0[9];unsigned char portalFlags;};
struct D2UnitStrc{int type;unsigned cls;int id;unsigned mode;ObjectData* object;char u18[0x160];int cachedType;unsigned cachedClass;int sizeX,sizeY;};
struct Game{char u0[0x106];unsigned char version;char u107[0x89];Act** acts;};
struct Tables{char u0[0x108];int actCount;};
struct Slot{Tables* tables;void* unused;};
extern Slot g_0000000141D259C0[]; // 0x0000000141D259C0
struct Op{Game*game;D2UnitStrc*object;D2UnitStrc*player;void*seed;int index;};
struct Coord{int x,y;};
unsigned char sub_0000000140212520(unsigned char,int); // 0x0000000140212520
int sub_0000000140237600(D2UnitStrc*); // 0x0000000140237600
int sub_00000001402376B0(D2UnitStrc*); // 0x00000001402376B0
Room* sub_00000001401F75B0(unsigned char,Act*,int,int,int*,int*,int); // 0x00000001401F75B0
Room* sub_0000000140265040(Room*,Coord*,Coord*,int,unsigned,unsigned,int,int,int); // 0x0000000140265040
int sub_000000014032EF00(Game*,D2UnitStrc*,Room*,int,int,int,int); // 0x000000014032EF00
__forceinline int SizeX(D2UnitStrc*u){if(u->cachedType!=u->type || u->cachedClass!=u->cls){u->cachedType=u->type;u->cachedClass=u->cls;u->sizeX=sub_0000000140237600(u);u->sizeY=sub_00000001402376B0(u);}return u->sizeX;}
inline int ActCount(unsigned char version){D2_ASSERT(version>=1 && version<=3);return g_0000000141D259C0[version].tables->actCount;}
inline void PortalFlags(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type==2);u->object->portalFlags|=5;}
// Non-original explicit D2R live cache prefix and current publication phase: actual size-cache stores retained, portal flag update after free coordinate selection.
// 0x0000000140395450
int sub_0000000140395450(Op*op){
 if(!op->object || op->object->mode!=2)return 0;
 D2_ASSERT(op->player && op->player->type==0);
 int count=ActCount(op->game->version);unsigned char act=sub_0000000140212520(op->game->version,73);D2_ASSERT(act<count);
 Coord c={0,0};int size=SizeX(op->player);
 act=sub_0000000140212520(op->game->version,73);
 Room* room=sub_00000001401F75B0(op->game->version,op->game->acts[act],73,0,&c.x,&c.y,size);D2_ASSERT(room);
 room=sub_0000000140265040(room,&c,nullptr,SizeX(op->player),0x1C09,0x1C09,0,50,1);
 if(!room)return 0;
 PortalFlags(op->object);
 D2_ASSERT(sub_000000014032EF00(op->game,op->player,room,c.x,c.y,0,0));return 1;
}
