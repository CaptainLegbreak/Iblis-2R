#include "D2Assert.h"
#include <cstring>
struct Game;struct Unit;
struct SlotState_1403E5120{int nSlot,nValue;Unit* pUnit;unsigned long long unknown10;void* payload;unsigned long long state20,state28;};
void sub_00000001403E5120(Unit*,int,SlotState_1403E5120*); // 0x00000001403E5120
// iblis: differs Unit and D2UnitStrc name the same actual unit carrier here.
void sub_00000001403E4A40(Game*,SlotState_1403E5120*,int); // 0x00000001403E4A40
// iblis: differs observed 48-byte slot state is the same physical event carrier called ModeChange by older declarations; Game is the same game pointer.
void sub_000000014042C5B0(Game*,Unit*,int); // 0x000000014042C5B0
struct Seed{unsigned low,high;};
inline unsigned Roll(Unit*unit){auto seed=reinterpret_cast<Seed*>(reinterpret_cast<char*>(unit)+0x28);auto next=static_cast<unsigned long long>(seed->low)*0x6AC690C5ull+seed->high;seed->low=static_cast<unsigned>(next);seed->high=static_cast<unsigned>(next>>32);return static_cast<unsigned>(next);}
// 0x0000000140488190
void sub_0000000140488190(Game*game,Unit*unit){D2_ASSERT(unit);auto next=Roll(unit);if(static_cast<int>(static_cast<unsigned>(next)%100)<20){SlotState_1403E5120 state;sub_00000001403E5120(unit,8,&state);memset(&state.payload,0,sizeof(state.payload));sub_00000001403E4A40(game,&state,1);}else sub_000000014042C5B0(game,unit,30);}



