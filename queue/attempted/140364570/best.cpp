#include "D2Assert.h"
// iblis: std:c++17
struct Game{char p[0x170];unsigned frame;};
struct Unit{char p[0xD8];Game* game;};
struct Detail3B0200{char p[0x1C];unsigned flags;char p2[4];float value;};
struct Timing_140182060;
int sub_000000014024A1E0(void*,Timing_140182060*,int); // 0x000000014024A1E0
void EVENT_SetEvent(Game*,Unit*,int,unsigned,int,int,int); // 0x00000001402EC310
// Only the fields this function touches are named.
// 0x0000000140364570
bool sub_0000000140364570(Unit* unit,void* unused,Detail3B0200* detail){D2_ASSERT(unit);auto game=unit->game;int value=sub_000000014024A1E0(unit,reinterpret_cast<Timing_140182060*>(detail),game->frame);if(value>=0){EVENT_SetEvent(game,unit,12,value,185,0,0);if(detail){if(value>0)detail->flags|=2;detail->value=static_cast<float>(value);}}return value==-1;}
