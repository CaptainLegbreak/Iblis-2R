#include "D2Assert.h"
struct Unit{int type;char pad[8];int mode;};struct Game{char pad[0x106];unsigned char version;char pad2[0x69];unsigned frame;};
struct Context{Game* game;Unit* unit;char pad[0x10];int id;};
struct D2TxtRecord_000000014029C050{char pad[0x9c];unsigned delay;char pad2[0x5f];unsigned char animated;};
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char,unsigned); // 0x14029C050
void sub_000000014027F320(Unit*,int); // 0x14027F320
void sub_0000000140336310(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x140336310
// 0x14036BA20
int sub_000000014036BA20(Context* context){auto unit=context->unit;if(unit&&unit->mode)return 0;auto record=sub_000000014029C050(context->game->version,context->id);sub_000000014027F320(context->unit,record->animated?1:2);if(record->animated)sub_0000000140336310(context->game,context->unit,1,context->game->frame+(record->delay>>8),nullptr,0,0,0);D2_ASSERT(context->unit&&context->unit->mode);return 1;}
