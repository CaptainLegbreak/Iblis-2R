// Ordinary object gameplay: complete modern93847 source and anchored ObjMode operate table.
#include "D2Assert.h"
struct Unit{int type;unsigned cls;int id;unsigned mode;};
struct Game{char u0[0x106];unsigned char version;char u107[0x69];unsigned frame;};
struct D2ObjOperateFnStrc{Game* game;Unit* object;Unit* player;void* seed;int index;};
struct D2TxtRecord_0000000140254330{char u0[0x98];unsigned frames[8];char uB8[0xB0];};
void UNITS_ChangeAnimMode(Unit*,int); // 0x0000000140238380
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char,unsigned); // 0x0000000140254330
void Event(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x00000001402EC000
inline unsigned Mode(const Unit* u){if(!u)return 0;return u->mode;}
void sub_00000001404486B0(Game*,Unit*,Unit*,int); // 0x00000001404486B0
// 0x000000014038E0A0
int sub_000000014038E0A0(D2ObjOperateFnStrc* op){
 if(Mode(op->object)!=0)return 0;
 sub_00000001404486B0(op->game,op->object,op->player,0);
 sub_00000001404486B0(op->game,op->object,op->player,1);
 UNITS_ChangeAnimMode(op->object,1);
 auto record=sub_0000000140254330(op->game->version,op->index);
 Event(op->game,op->object,1,(record->frames[1]>>8)+op->game->frame+1,nullptr,0,0,0);
 D2_ASSERT(Mode(op->object)!=0);return 1;
}
