// Complete primary Preset.cpp1594 FreePresetUnit and782 FreeMapAI, actual D2ItemsWorld/D2GameObjs records.
struct MapAIPosition{int action,x,y;};
struct MapAI{int count;MapAIPosition*positions;};
struct PresetUnit{int mode,index,x;PresetUnit*next;MapAI*mapAI;int type,y,spawned;};
static_assert(sizeof(PresetUnit)==48,"actual naturally aligned preset extent");
struct HeapInit_14075F1C0;
HeapInit_14075F1C0*sub_000000014075F1C0(); // 0x14075F1C0
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct Allocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D26390; // 0x141D26390
struct _RTL_SRWLOCK{void*Ptr;};
extern _RTL_SRWLOCK g_0000000141D26428; // 0x141D26428
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
void sub_0000000140B4DDE0(void*,char*); // 0x140B4DDE0
inline void FreeMapAI(MapAI*map){sub_000000014075F1C0();if(map->positions)reinterpret_cast<Allocator*>((char*)&allocator)->Free(map->positions);sub_000000014075F1C0();reinterpret_cast<Allocator*>((char*)&allocator)->Free(map);}
// Current FreeRoom caller independently proves the actual single PresetUnit* input. Library pool API stays opaque.
// 0x1402A1090
void sub_00000001402A1090(PresetUnit*unit){if(unit->mapAI)FreeMapAI(unit->mapAI);AcquireSRWLockExclusive(&g_0000000141D26428);sub_0000000140B4DDE0(&g_0000000141D26390,reinterpret_cast<char*>(unit));ReleaseSRWLockExclusive(&g_0000000141D26428);}

