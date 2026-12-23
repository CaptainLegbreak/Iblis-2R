// Source by chat 2r-mkh0 (esk), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// iblis: std:c++17
// Complete primary Dungeon.cpp334 + DrlgRoom.cpp959/965, modern dataset-free one-Room API.
#include "D2Assert.h"
#include <vcruntime_new.h>
using U64=unsigned long long;
struct Room;
struct RoomEx{char gap0[0x10];RoomEx**nearby;U64 nearbyCount;char gap20[0x38];Room*room;};
struct Room{Room**adjacent;char gap8[0x10];RoomEx*extra;char gap20[0x20];unsigned count;};
struct D2AllocatorStrc{virtual void Slot0();virtual void*Alloc(U64,U64);};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x1407D0100
// Full real ReorderNearRoomList, current vector-size counters U64; actual destination room count storedDWORD by caller.
inline U64 Reorder(RoomEx*r,Room**out){U64 count=0;for(U64 i=0;i<r->nearbyCount;++i){if(r->nearby[i]->room){out[count]=r->nearby[i]->room;++count;}}for(U64 i=count;i<r->nearbyCount;++i)out[i]=nullptr;return count;}
// 0x14023C440
void DUNGEON_InitAdjacentRoomList(Room*r){unsigned count=(unsigned)r->extra->nearbyCount;sub_00000001407D0100();void*storage=reinterpret_cast<D2AllocatorStrc*>((char*)&allocator)->Alloc(U64(count)*sizeof(Room*),8);auto data=::new(storage) Room*[U64(count)]();r->adjacent=data;r->count=(unsigned)Reorder(r->extra,data);for(unsigned i=0;i<r->count;++i){auto other=r->adjacent[i];D2_ASSERT(other);if(other!=r)other->count=(unsigned)Reorder(other->extra,other->adjacent);}}
