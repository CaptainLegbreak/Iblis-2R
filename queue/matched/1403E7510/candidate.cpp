#include "D2Assert.h"
// Non-original partial object-operation context and room-chain layouts.
struct Level{char pad[0x1f8];int id;};struct RoomEx{char pad[0x90];Level* level;};struct D2ActiveRoomStrc{char pad[0x18];RoomEx* roomEx;};
struct D2UnitStrc{char pad[0xb2];unsigned short interact;char p[4];void* target;char p2[0x64];unsigned dwFlagEx;};
struct Game{char pad[0x106];unsigned char version;char p[0x69];unsigned frame;};
struct Context{Game* game;D2UnitStrc* unit;};
typedef void(*Operation)(Context*);
extern Operation g_000000014164D7B0[10]; // 0x000000014164D7B0
void D2GAME_OBJECTS_TrapHandler8_9(Context*); // 0x00000001403E70B0
unsigned short OBJRGN_GetTrapMonsterId(Context*); // 0x0000000140336F00
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
unsigned char DATATBLS_GetActFromLevel(unsigned char,int); // 0x00000001402593D0
void Event(Game*,D2UnitStrc*,int,unsigned,void*,int,int,int); // 0x0000000140336310
// iblis: differs D2UnitStrc is the same ABI unit pointer represented by this unit's labelled partial layout.
void sub_00000001402AA2B0(D2UnitStrc*); // 0x00000001402AA2B0
// 0x00000001403E7510
void sub_00000001403E7510(Context* context,unsigned char operation){
 if(operation>=10)return;
 auto callback=g_000000014164D7B0[operation];if(!callback)return;
 if(callback==D2GAME_OBJECTS_TrapHandler8_9){auto id=OBJRGN_GetTrapMonsterId(context);auto room=UNITS_GetRoom(context->unit);// Non-original volatile snapshot retains the retail eager context load before the ID predicate.
Game* game=*(Game* volatile*)&context->game;if(id==234&&room&&!DATATBLS_GetActFromLevel(game->version,room->roomEx->level->id))return;}
 Event(context->game,context->unit,4,context->game->frame+35,nullptr,0,0,0);
 auto unit=context->unit;D2_ASSERT(unit);unit->target=nullptr;unit->interact=13;sub_00000001402AA2B0(unit);unit->dwFlagEx|=0x400;
}
