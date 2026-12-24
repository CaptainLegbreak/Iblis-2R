#include "D2Assert.h"
#include <cstring>
struct Game;struct Unit;
struct SlotState_14038CB80{int nSlot,nValue;Unit* pUnit;unsigned long long unknown10;void* payload;unsigned long long state20,state28;};
void sub_000000014038CB80(Unit*,int,SlotState_14038CB80*); // 0x000000014038CB80
// iblis: differs Unit and D2UnitStrc name the same actual unit carrier here.
void sub_000000014038C4A0(Game*,SlotState_14038CB80*,int); // 0x000000014038C4A0
// iblis: differs observed 48-byte slot state is the same physical event carrier called ModeChange by older declarations; Game is the same game pointer.
void sub_00000001403D47E0(Game*,Unit*,int); // 0x00000001403D47E0
struct Seed{unsigned low,high;};
inline unsigned Roll(Unit*unit){auto seed=reinterpret_cast<Seed*>(reinterpret_cast<char*>(unit)+0x28);auto next=static_cast<unsigned long long>(seed->low)*0x6AC690C5ull+seed->high;seed->low=static_cast<unsigned>(next);seed->high=static_cast<unsigned>(next>>32);return static_cast<unsigned>(next);}
// 0x000000014043C8D0
void sub_000000014043C8D0(Game*game,Unit*unit){D2_ASSERT(unit);auto next=Roll(unit);if(static_cast<int>(static_cast<unsigned>(next)%100)<20){SlotState_14038CB80 state;sub_000000014038CB80(unit,8,&state);memset(&state.payload,0,sizeof(state.payload));sub_000000014038C4A0(game,&state,1);}else sub_00000001403D47E0(game,unit,30);}



