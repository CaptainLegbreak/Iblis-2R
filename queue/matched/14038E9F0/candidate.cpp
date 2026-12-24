#include "D2Assert.h"
// Non-original observed spawn context and versioned count prefixes.
struct D2UnitStrc;struct D2GameStrc{char pad[0x106];unsigned char version;};struct Context{D2GameStrc* game;D2UnitStrc* unit;};struct Level{char pad[0x1f8];int id;};struct RoomEx{char pad[0x90];Level* level;};struct D2ActiveRoomStrc{char pad[0x18];RoomEx* roomEx;};struct D2DataTablesStrc{char pad[0xF60];int count;};struct D2DataTablesSlotStrc{D2DataTablesStrc* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
unsigned char DATATBLS_GetActFromLevel(unsigned char,int); // 0x0000000140212520
void* sub_00000001403E47F0(D2GameStrc*,D2UnitStrc*,int,int,int); // 0x00000001403E47F0
// 0x000000014038E9F0
void sub_000000014038E9F0(Context* context,short id){if(id<0)return;auto game=context->game;unsigned char version=game->version;D2_ASSERT(version>=1&&version<=3);if(id>=g_aDataTables[version].pDataTables->count)return;auto room=UNITS_GetRoom(context->unit);/* non-original eager pointer read retains observed game snapshot before the id/room tests. */game=*(D2GameStrc* volatile*)&context->game;if(id==234&&room&&!DATATBLS_GetActFromLevel(game->version,room->roomEx->level->id))return;if(!sub_00000001403E47F0(context->game,context->unit,id,8,-1)){if(!sub_00000001403E47F0(context->game,context->unit,id,8,1))sub_00000001403E47F0(context->game,context->unit,id,8,3);}}
