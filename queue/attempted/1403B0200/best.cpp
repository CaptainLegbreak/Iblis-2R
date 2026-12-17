#include "D2Assert.h"
#include <emmintrin.h>
// iblis: std:c++17
struct Game{char p[0x170];unsigned frame;};
struct Unit{char p[0xD8];Game* game;};
struct Detail3B0200{char p[0x1C];unsigned flags;char p2[4];float value;};
int sub_0000000140291130(Unit*,Detail3B0200*,unsigned); // 0x0000000140291130
void sub_0000000140336780(Game*,Unit*,int,unsigned,int,int,int); // 0x0000000140336780
// Non-original partial fields and explicit full-vector integer-to-float conversion represent observed MOVD/CVTDQ2PS.
// 0x00000001403B0200
bool sub_00000001403B0200(Unit* unit,void* unused,Detail3B0200* detail){D2_ASSERT(unit);auto game=unit->game;int value=sub_0000000140291130(unit,detail,game->frame);if(value>=0){sub_0000000140336780(game,unit,12,value,185,0,0);if(detail){if(value>0)detail->flags|=2;_mm_store_ss(&detail->value,_mm_cvtepi32_ps(_mm_cvtsi32_si128(value)));}}return value==-1;}
