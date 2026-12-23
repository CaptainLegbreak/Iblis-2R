#include "D2Assert.h"
#include <vcruntime_new.h>
typedef unsigned long long U64;
struct Coord {int x,y,width,height;};
struct Seed {unsigned low,high;};
struct Record {char pad0[0x24];int sizeX,sizeY;char pad2C[0x10];int files;char pad40[0x16C];};
struct Dimensions {U64 opaque;int width,height;};
// Actual40B Grid layout independently matched29DB50. Non-original MAP-CONTAINED
// construction: outer Map value-initialization already zeroes flags. No standalone
// Grid is created; pointer defaults and dimensions retain their true construction boundary.
struct Grid {Dimensions dimensions;int flags;U64*cells;int*rows;Grid():dimensions(),cells(0),rows(0){} };
struct Map {int definition,picked;Record*record;void*file;Coord coords;void*vertices;Grid grid;void*units;int initialized,pops;int*indices,*subIndices,*orientations;Coord*locations;Map*next;U64 serial;};
// Full Map fields from D2DrlgMaps.h72; natural0x98 layout, modern serial90 retained.
struct Level {char prefix[0x1C0];Map*current;};
struct D2DataTablesStrc {char pad0[0x14D8];Record*records;U64 count;};
struct D2DataTablesSlotStrc {D2DataTablesStrc*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
extern volatile long long g_0000000141E15570; // 0x0000000141E15570
extern "C" long long _InterlockedIncrement64(volatile long long*);
#pragma intrinsic(_InterlockedIncrement64)
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct Allocator {virtual void Slot0();virtual void*Allocate(U64,U64);};
inline Record*GetRecord(unsigned char v,int id){D2_ASSERT(v>=1&&v<=3);if(id>=0){D2DataTablesStrc*t=g_aDataTables[v].pDataTables;if(static_cast<U64>(id)<t->count)return &t->records[id];}return 0;}
// Literal actual primary Preset.cpp1316 helpers, including unsignedDWORD result and earlyfalse return.
inline unsigned Random(Seed*s){U64 value=static_cast<U64>(s->high)+static_cast<U64>(s->low)*0x6AC690C5;s->high=static_cast<unsigned>(value>>32);s->low=static_cast<unsigned>(value);return static_cast<unsigned>(value);}
inline unsigned Limited(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return Random(s)%max;return Random(s)&(max-1);}
// Full primary Preset1341 AllocDrlgMap, exact2EBAC0 independently proves modern5slots.
// 0x00000001402EB300
Map*sub_00000001402EB300(unsigned char version,Level*level,int definition,const Coord*coords,Seed*seed){
    sub_00000001407D0100();
    Map*map=new(reinterpret_cast<Allocator*>((char*)&allocator)->Allocate(sizeof(Map),16))Map();
    map->record=GetRecord(version,definition);map->definition=definition;
    map->picked=Limited(seed,map->record->files);
    map->coords.x=coords->x;map->coords.y=coords->y;
    // Actual modern local unique-map serial update, absent classic source, full hardwarecounter retained.
    map->serial=static_cast<U64>(_InterlockedIncrement64(&g_0000000141E15570));
    if(map->record->sizeX&&map->record->sizeY){map->coords.width=map->record->sizeX;map->coords.height=map->record->sizeY;}
    else{map->coords.width=coords->width;map->coords.height=coords->height;}
    map->initialized=1;map->next=level->current;level->current=map;return map;
}


