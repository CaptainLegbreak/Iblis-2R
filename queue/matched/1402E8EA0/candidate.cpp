// Complete primary Preset.cpp1594 FreePresetUnit and782 FreeMapAI, actual D2ItemsWorld/D2GameObjs records.
struct MapAIPosition{int action,x,y;};
struct MapAI{int count;MapAIPosition*positions;};
struct PresetUnit{int mode,index,x;PresetUnit*next;MapAI*mapAI;int type,y,spawned;};
static_assert(sizeof(PresetUnit)==48,"actual naturally aligned preset extent");
struct HeapInit_1407D0100;
HeapInit_1407D0100*sub_00000001407D0100(); // 0x1407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct Allocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E15610; // 0x141E15610
struct _RTL_SRWLOCK{void*Ptr;};
extern _RTL_SRWLOCK g_0000000141E156A8; // 0x141E156A8
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
void sub_0000000140BC8180(void*,char*); // 0x140BC8180
inline void FreeMapAI(MapAI*map){sub_00000001407D0100();if(map->positions)reinterpret_cast<Allocator*>((char*)&allocator)->Free(map->positions);sub_00000001407D0100();reinterpret_cast<Allocator*>((char*)&allocator)->Free(map);}
// Current FreeRoom caller independently proves the actual single PresetUnit* input. Library pool API stays opaque.
// 0x1402E8EA0
void sub_00000001402E8EA0(PresetUnit*unit){if(unit->mapAI)FreeMapAI(unit->mapAI);AcquireSRWLockExclusive(&g_0000000141E156A8);sub_0000000140BC8180(&g_0000000141E15610,reinterpret_cast<char*>(unit));ReleaseSRWLockExclusive(&g_0000000141E156A8);}

