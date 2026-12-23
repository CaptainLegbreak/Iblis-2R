// Newly source-identified TileGrid: full RoomTile1213 + actual modern three RowArrays from complete Preset AddMapTiles parent.
#include <vcruntime_new.h>
using U64=unsigned long long;
struct Entry_1402EC080;
template<class T>struct Array{T*data;U64 size,capacity;Array():data(nullptr),size(0),capacity(0){}};
struct TileGrid{char header[0x10];int walls,floors,roofs;int gap1C;Array<Entry_1402EC080>wall;U64 wallCount;Array<Entry_1402EC080>floor;U64 floorCount;Array<Entry_1402EC080>roof;U64 roofCount;};
static_assert(sizeof(TileGrid)==0x80,"actualsourcecontainerextent");
struct Room{char gap0[0x88];TileGrid*tiles;};
struct D2AllocatorStrc{virtual void Slot0();virtual void*Alloc(U64,U64);};
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x1407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
// 0x1402FB7D0
void DRLGROOMTILE_AllocTileGrid(Room*r){if(!r->tiles){sub_00000001407D0100();void*memory=reinterpret_cast<D2AllocatorStrc*>((char*)&allocator)->Alloc(sizeof(TileGrid),16);r->tiles=::new(memory)TileGrid();}}
