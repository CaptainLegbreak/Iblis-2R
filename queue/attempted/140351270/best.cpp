#include "D2Assert.h"
struct Game39C790{char p0[0x106];unsigned char version;};
struct Unit39C790{int type;char p4[8];int mode;char p10[0x18];unsigned low,high;};
int sub_000000014023B4A0(Unit39C790*,int); // 0x000000014023B4A0
int sub_000000014023C840(Unit39C790*); // 0x000000014023C840
int sub_0000000140350D20(Game39C790*,Unit39C790*,int); // 0x0000000140350D20
// Non-original minimal live unit/game prefixes; unused second incoming ABI slot retained as observed.
// 0x0000000140351270
int sub_0000000140351270(Game39C790* game,void* unused,Unit39C790* unit,int value,int enable){if(!enable)return sub_0000000140350D20(game,unit,value);int chance=sub_000000014023B4A0(unit,game->version!=1);if(chance>0){D2_ASSERT(unit);if(unit->type==0 && sub_000000014023C840(unit) && unit->mode!=2)chance/=3;auto seed=(unsigned long long)unit->low*0x6AC690C5+unit->high;unit->low=(unsigned)seed;unit->high=(unsigned)(seed>>32);if((int)((unsigned)seed%100)<chance)return 1;}return sub_0000000140350D20(game,unit,value);}
