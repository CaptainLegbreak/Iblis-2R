// Complete primary Preset.cpp958/909 FreeDrlgGridsFromPresetRoom and DrlgGrid530 FreeGrid.
// Modern field Clear exactly follows independently MATCHED301140's actual heap recheck boundary.
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct Allocator{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
struct Grid{char prefix[0x18];unsigned long long*cells;int*rows;void Clear(){if(rows){sub_00000001407D0100();if(rows)reinterpret_cast<Allocator*>((char*)&allocator)->Free(rows);}cells=nullptr;rows=nullptr;}};
struct File{char prefix[0x1C];int walls,floors;};
struct Map{char prefix[0x10];File*file;};
struct Preset{char prefix[8];Map*map;char gap10[8];Grid walls[4],types[4],floor[2],cell;};
struct Room{char prefix[0x40];Preset*preset;};
// 0x00000001402E98F0
void sub_00000001402E98F0(Room*room){auto p=room->preset;if(p&&p->map){auto file=p->map->file;if(file){const int wallCount=file->walls;for(int i=0;i<wallCount;++i){p->types[i].Clear();p->walls[i].Clear();}const int floorCount=file->floors;for(int i=0;i<floorCount;++i)p->floor[i].Clear();p->cell.Clear();}}}

