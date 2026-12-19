// Ordinary object gameplay: complete modern93847 source and anchored ObjMode operate table.
#include "D2Assert.h"
struct Unit{int type;unsigned cls;int id;unsigned mode;};
struct Game{char u0[0x106];unsigned char version;char u107[0x69];unsigned frame;};
struct D2ObjOperateFnStrc{Game* game;Unit* object;Unit* player;void* seed;int index;};
struct D2TxtRecord_000000014029C050{char u0[0x98];unsigned frames[8];char uB8[0xB0];};
void sub_000000014027F320(Unit*,int); // 0x000000014027F320
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char,unsigned); // 0x000000014029C050
void sub_0000000140336310(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x0000000140336310
inline unsigned Mode(const Unit* u){if(!u)return 0;return u->mode;}
void sub_00000001404944D0(Game*,Unit*,Unit*,int); // 0x00000001404944D0
// 0x00000001403E6640
int sub_00000001403E6640(D2ObjOperateFnStrc* op){
 if(Mode(op->object)!=0)return 0;
 sub_00000001404944D0(op->game,op->object,op->player,0);
 sub_00000001404944D0(op->game,op->object,op->player,1);
 sub_000000014027F320(op->object,1);
 auto record=sub_000000014029C050(op->game->version,op->index);
 sub_0000000140336310(op->game,op->object,1,(record->frames[1]>>8)+op->game->frame+1,nullptr,0,0,0);
 D2_ASSERT(Mode(op->object)!=0);return 1;
}
