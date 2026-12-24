// Complete modernWell unpaired58FD00 + primaryObjMode1938 and Objects.cpp2316 helpers.
#include "D2Assert.h"
struct Record{char u0[0x134];int parm[8];};
struct Data{Record* record;unsigned char charges;};
struct Unit{int type;unsigned cls;int id;unsigned mode;Data* data;};
struct Game{char u0[0x170];unsigned frame;};
struct Op{Game* game;Unit* object;Unit* player;void* seed;int index;};
void UNITS_ChangeAnimMode(Unit*,int); // 0x0000000140238380
unsigned char sub_0000000140236B10(Unit*); // 0x0000000140236B10
// iblis: differs same established D2UnitStrc_140236B10 prefix, local Unit name; pointer ABI unchanged.
int sub_0000000140395F30(Game*,Unit*,Record*); // 0x0000000140395F30
void Event(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x00000001402EC000
inline unsigned Mode(Unit*u){if(!u)return 0;return u->mode;}
inline Record* ObjectRecord(Unit*u){D2_ASSERT(u);if(u->type==2)return u->data->record;D2_ASSERT(u->type==2);return nullptr;}
inline unsigned char RegenerateMax(Record*r){return 2*r->parm[2];}
inline void SetCharge(Unit*u,unsigned char c){D2_ASSERT(u);D2_ASSERT(u->type==2);u->data->charges=c;}
// 0x0000000140396190
int sub_0000000140396190(Op*op){
 if(Mode(op->object)!=0 && Mode(op->object)!=1)return 0;
 auto record=ObjectRecord(op->object);unsigned char charges=sub_0000000140236B10(op->object);int half=RegenerateMax(record)/2;
 if(charges && sub_0000000140395F30(op->game,op->player,record)){
 --charges;if(charges==0)UNITS_ChangeAnimMode(op->object,2);else if(charges==half)UNITS_ChangeAnimMode(op->object,1);
 SetCharge(op->object,charges);Event(op->game,op->object,2,op->game->frame+1+record->parm[0],nullptr,0,0,0);return 1;
 }
 return charges!=0;
}
