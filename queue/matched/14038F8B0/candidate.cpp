// Source-anchored Ancients quest doors: complete modern546FE0/549CF0 +primarya5q5.cpp1306/1424.
#include "D2Assert.h"
struct Game;struct D2UnitStrc;struct D2ActiveRoomStrc;
struct D2UnitStrc{int type;unsigned cls;int id;unsigned mode;char u10[0xA2];unsigned short sound;char uB4[4];D2UnitStrc* soundUnit;char uC0[0x64];unsigned flags;};
struct Quest{int id;char u4[0xD];unsigned char notIntro;char u12[0xE];unsigned char defeated;char u21[0x47];unsigned char activated;char u69[0x17];int doorMode;char u84[0x26C];int filter;char u2F4[0x1C];Quest* prev;};
struct Control{Quest* last;};
struct Game{char u0[0x106];unsigned char version;char u107[0x69];unsigned frame;char u174[0x2064];Control* control;};
struct DrlgRoom{char u0[0x50];unsigned flags;};
struct D2ActiveRoomStrc{char u0[0x18];DrlgRoom* drlg;};
struct ObjectOperation{Game* game;D2UnitStrc* unit;D2UnitStrc* player;void* seed;int id;};
struct D2TxtRecord_000000014029C050{char u0[0x98];unsigned frames[8];char uB8[0xB0];};
struct BitBuffer{unsigned char* data;};
BitBuffer* sub_000000014030DF30(Game*,D2UnitStrc*); // 0x000000014030DF30
// iblis: differs same proved Owner_14030DF30 game and Unit_14030DF30 prefixes; actual return BitBuffer entry, pointer ABI unchanged.
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
void sub_000000014027F320(D2UnitStrc*,int); // 0x000000014027F320
// iblis: differs same established Unit prefix, D2UnitStrc name only; pointer ABI unchanged.
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char,unsigned); // 0x000000014029C050
void sub_0000000140336310(Game*,D2UnitStrc*,int,unsigned,void*,int,int,int); // 0x0000000140336310
// iblis: differs D2UnitStrc is the canonical Unit liveprefix, same physical pointer ABI and full8formals.
void sub_00000001402AA2B0(D2UnitStrc*); // 0x00000001402AA2B0
void OBJECTS_VisitRoomTiles(ObjectOperation*); // 0x0000000140411E50
inline unsigned Mode(D2UnitStrc*u){if(!u)return 0;return u->mode;}
inline Quest* FindQuest(Game*g,int id){auto c=g->control;if(c)for(auto q=c->last;q;q=q->prev)if(q->id==id)return q;return nullptr;}
inline void Sound(D2UnitStrc*u,unsigned short id,D2UnitStrc*target){D2_ASSERT(u);u->sound=id;u->soundUnit=target;sub_00000001402AA2B0(u);u->flags|=0x400;}
// 0x000000014038F8B0
int sub_000000014038F8B0(ObjectOperation*op){
 if(Mode(op->unit)>2)return 0;auto q=FindQuest(op->game,35);
 switch(Mode(op->unit)){
 case 0:if(!q->defeated){sub_000000014027F320(op->unit,1);q->doorMode=2;return 1;}OBJECTS_VisitRoomTiles(op);break;
 case 2:if(!q->defeated){Sound(op->player,20,op->player);}else if(q->activated){sub_000000014027F320(op->unit,0);q->doorMode=0;}
 case 1:if(!q->defeated){Sound(op->player,20,op->player);sub_000000014027F320(op->unit,2);}else{q->doorMode=0;sub_000000014027F320(op->unit,0);}break;
 }
 return 1;
}
