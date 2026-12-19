#include "D2Assert.h"
struct D2GameStrc;struct D2UnitStrc;struct Game;struct Unit;struct ModeChange;
struct SlotState_1403E5120{int slot,value;D2UnitStrc*unit;unsigned long long p18,p20,p28;};
void sub_00000001403E5120(D2UnitStrc*,int,ModeChange*); // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc*,ModeChange*,int); // 0x00000001403E4A40
void sub_000000014042C5B0(Game*,Unit*,int); // 0x000000014042C5B0
struct State{char gap[0x44];int busy;};
struct Request{State*state;unsigned long long a8,token,a18;int a20,enabled;};
// Non-original request/carrier names. Actual 48-byte slot state and canonical dispatch boundaries.
// 0x00000001404AFAB0
void sub_00000001404AFAB0(Game*game,Unit*unit,Request*request){auto token=request->token;int enabled=request->enabled;D2_ASSERT(unit);if(request->state->busy){sub_000000014042C5B0(game,unit,50);return;}if(enabled){request->state->busy=1;SlotState_1403E5120 state;sub_00000001403E5120(reinterpret_cast<D2UnitStrc*>(unit),4,reinterpret_cast<ModeChange*>(&state));state.p18=token;sub_00000001403E4A40(reinterpret_cast<D2GameStrc*>(game),reinterpret_cast<ModeChange*>(&state),1);}else{sub_000000014042C5B0(game,unit,10);}}

