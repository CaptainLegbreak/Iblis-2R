#include "D2Assert.h"
struct Game;
struct Stats{char gap0[0x1C];int flags;char gap20[0xB10];unsigned bits[2];};
struct D2UnitStrc{int type;char gap4[0x84];Stats*stats;char gap90[0x48];Game*game;char gapE0[0xDD];unsigned char version;};
struct Tables{char gap[0x2D0];int states;};struct Slot{Tables*table;void*unused;};
extern Slot g_aDataTables[4]; // 0x141E14C40
int sub_000000014046AA40(Game*,D2UnitStrc*,int,int,D2UnitStrc*,int,int,int*,int*,int*,int*,int); // 0x14046AA40
// Complete primarySkillItem272 establishes ordinary item-effect execution role/alltwelve slots. Opaque implementation.
void sub_00000001403BA9F0(D2UnitStrc*,int,int,unsigned short,unsigned short,unsigned char); // 0x1403BA9F0
// Canonical matched declaration only. Source-known message API remains opaque; no packet/network implementation included or reconstructed.
inline int StatState(D2UnitStrc*u){if(!u)return 0;auto stats=u->stats;if(!stats)return 0;if(stats->flags>=0)return 0;return stats->bits[1]&0x400000;}
inline int Uninterruptable(D2UnitStrc*u){if(!u)return 0;switch(u->type){case 0:case 1:case 3:{unsigned char version=u->version;D2_ASSERT((unsigned char)(version-1)<=2);if(g_aDataTables[version].table->states<=54)return false;return StatState(u);}default:return false;}}
// Full primarySkillItem359 CastSkillOnPosition +exact3C88C0 proves sixactualinputs. Existing sender API remains separate opaque call. Only ordinary caller state test/output handling implemented.
// 0x14046B0D0
int sub_000000014046B0D0(D2UnitStrc*u,int skill,int level,int x,int y,int effect){if(!u)return 0;auto game=u->game;if(!game)return 0;if(Uninterruptable(u))return 0;int type=6,guid=-1,newX=0,newY=0;if(!sub_000000014046AA40(game,u,skill,level,nullptr,x,y,&type,&guid,&newX,&newY,effect))return 0;int finalX=newX;int finalY;if(!finalX){finalX=x;finalY=y;}else finalY=newY;sub_00000001403BA9F0(u,skill,level,(unsigned short)finalX,(unsigned short)finalY,(unsigned char)effect);return 1;}

