#include "D2Assert.h"
struct D2GameStrc;struct Holder4860{char p0[0x18];void* current;};
struct D2UnitStrc {int type,classId,id,mode;char p10[0xF0];Holder4860*holder;char p108[0x1C];unsigned flags,flags2;int owner;};
struct ModeChange{int slot,value;D2UnitStrc* unit;unsigned long long field10;int x,y;unsigned char state,field21;unsigned short field22;unsigned field24;unsigned long long field28;};
void sub_000000014038AF60(D2GameStrc*,ModeChange*); // 0x000000014038AF60
// 0x000000014038C2C0
int sub_000000014038C2C0(D2GameStrc* game,D2UnitStrc* unit,int mode){D2_ASSERT(unit);if(unit->holder)unit->holder->current=0;unit->owner=-1;if(mode!=0 && mode!=12){if(unit->flags&0x10000)return 1;if(unit->type==0){if(unit->mode==0 || unit->mode==17)return 1;}else if(unit->type==1){if(unit->mode==0 || unit->mode==12)return 1;}else if(unit->flags2&0x4000000)return 1;}ModeChange args={1,0,unit};sub_000000014038AF60(game,&args);return 0;}

