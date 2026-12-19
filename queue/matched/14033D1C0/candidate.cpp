#include "D2Assert.h"
// Non-original partial player throttle data and game-frame prefix.
struct PlayerData{char pad[0x1f4];int frame;};struct D2UnitStrc{int type;char pad[0xc];PlayerData* data;};// Non-original volatile frame view retains the retail branch-local snapshots.
struct Game{char pad[0x170];volatile int frame;};
int sub_000000014033CF90(D2UnitStrc*,unsigned short,unsigned short); // 0x000000014033CF90
void sub_000000014033AB30(D2UnitStrc*); // 0x000000014033AB30
// 0x000000014033D1C0
int sub_000000014033D1C0(Game* game,D2UnitStrc* unit,unsigned short x,unsigned short y,unsigned short* outX,unsigned short* outY){D2_ASSERT(unit);D2_ASSERT(unit->type==0);auto data=unit->data;if(!data)return 2;int result=sub_000000014033CF90(unit,x,y);if(result){if(game->frame-data->frame>25)sub_000000014033AB30(unit);return result;}data->frame=game->frame;*outX=x;*outY=y;return 0;}
