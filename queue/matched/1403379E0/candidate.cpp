#include "D2Assert.h"
// Full primary PlrModes.cpp1163 StartXY_AttackCastThrowKickSpecialSequence.
// Source identity: independently controlled player-start chart141572470 XY column;
// all ordinary event/skill dependencies retained opaque, no downstream implementations reconstructed.
struct D2UnitStrc;
struct D2DynamicPathStrc{char unknown00[0x70];D2UnitStrc*hTarget;};
struct D2UnitStrc{unsigned dwUnitType;char unknown04[0x34];D2DynamicPathStrc*pDynamicPath;char unknown40[0xE4];unsigned dwFlags;};
struct Game_14032D230;
void sub_0000000140236B70(D2UnitStrc*,unsigned short,unsigned short); // 0x0000000140236B70
void sub_000000014032D230(Game_14032D230*,D2UnitStrc*,int); // 0x000000014032D230
// iblis: differs the proved common Unit prefix is named D2UnitStrc here, preserving its physical pointer ABI.
void sub_000000014032C900(D2UnitStrc*); // 0x000000014032C900
// iblis: differs identical physical Unit pointer, with the independently proved common source layout named D2UnitStrc.
void sub_000000014032D9E0(Game_14032D230*,D2UnitStrc*); // 0x000000014032D9E0
// iblis: differs identical physical Game and Unit pointers use the source gameplay names here.
void sub_000000014032DA60(Game_14032D230*,D2UnitStrc*); // 0x000000014032DA60
// iblis: differs identical physical Game and Unit pointer arguments, using the source common prefix names here.
int sub_0000000140366920(Game_14032D230*,D2UnitStrc*); // 0x0000000140366920
// iblis: differs identical physical Game and Unit pointer arguments, retaining the actual int result even though this source ignores it.
// Actual Units.cpp1043 and Path.cpp1275 bodies, specialized naturally for the source nullptr target.
inline void UNITS_ClearTarget(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->dwUnitType==0||u->dwUnitType==1||u->dwUnitType==3);u->pDynamicPath->hTarget=nullptr;}
// 0x00000001403379E0
void sub_00000001403379E0(Game_14032D230*game,D2UnitStrc*player,int mode,int x,int y){
 // non-original: preserve the observed full32 coordinate setup at this Win64 call boundary.
 // The canonical verified setter consumes only the low16 bits; this view changes no input bits it reads.
 using CoordSetter32=void(*)(D2UnitStrc*,int,int);
 reinterpret_cast<CoordSetter32>(sub_0000000140236B70)(player,x,y);
 sub_000000014032D230(game,player,mode);
 UNITS_ClearTarget(player);
 sub_000000014032C900(player);
 sub_000000014032D9E0(game,player);
 sub_000000014032DA60(game,player);
 player->dwFlags&=~0x40u;
 sub_0000000140366920(game,player);
}
