#include "D2Assert.h"
// iblis: std:c++17
struct Game{char p[0x170];unsigned frame;};
struct Unit{char p[0xD8];Game* game;};
struct Detail3B0200{char p[0x1C];unsigned flags;char p2[4];float value;};
struct Timing_1401B94F0;
int sub_0000000140291130(void*,Timing_1401B94F0*,int); // 0x0000000140291130
void EVENT_SetEvent(Game*,Unit*,int,unsigned,int,int,int); // 0x0000000140336780
// Only the fields this function touches are named.
// 0x00000001403B0200
bool sub_00000001403B0200(Unit* unit,void* unused,Detail3B0200* detail){D2_ASSERT(unit);auto game=unit->game;int value=sub_0000000140291130(unit,reinterpret_cast<Timing_1401B94F0*>(detail),game->frame);if(value>=0){EVENT_SetEvent(game,unit,12,value,185,0,0);if(detail){if(value>0)detail->flags|=2;detail->value=static_cast<float>(value);}}return value==-1;}
