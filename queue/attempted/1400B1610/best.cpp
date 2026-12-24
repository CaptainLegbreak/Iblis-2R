#include "D2Assert.h"
struct Unit{char prefix[0x1bd];unsigned char version;};
Unit*sub_000000014006B290(int); // 0x14006B290
extern int g_PlayerIndex; // 0x141DD2314
struct Level{char prefix[0x1f8];int id;};struct RoomEx{char prefix[0x90];Level*level;};struct D2ActiveRoomStrc{char prefix[0x18];RoomEx*ex;};
struct D2UnitStrc;D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
struct LevelRecord{char data[0x194];};struct D2DataTablesStrc;struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*pUnused;};extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141D259C0
struct LevelsTables{char prefix[0x1480];LevelRecord*records;int count;};
__forceinline LevelRecord*Levels(unsigned char version,int id){D2_ASSERT(version>=1&&version<=3);if(id>0){auto t=reinterpret_cast<LevelsTables*>(g_aDataTables[version].pDataTables);if(id<t->count)return&t->records[id];}return nullptr;}
inline bool Field15(unsigned char v,int id){auto record=Levels(v,id);return record&&record->data[0x15]!=0;}
inline unsigned char Field16(unsigned char v,int id){auto record=Levels(v,id);return record?(unsigned char)record->data[0x16]:0;}
// non-original typed Levels-table prefix view preserves observed pointer/count offsets; independent property getters intentionally reload after first output publication.
// 0x1400B1610
void sub_00000001400B1610(int*first,int*second){auto unit=sub_000000014006B290(g_PlayerIndex);*first=0;*second=0;if(unit){auto room=UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(unit));int id=room?room->ex->level->id:0;auto version=unit->version;*first=Field15(version,id);*second=Field16(version,id)!=0;}}
