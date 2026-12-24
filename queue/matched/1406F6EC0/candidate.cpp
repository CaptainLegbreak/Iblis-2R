struct RTL_SRWLOCK{void*Ptr;};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK*);
extern RTL_SRWLOCK* g_0000000141CEDCD8; // 0x0000000141CEDCD8
struct Item;
extern Item** g_00000001418A7498; // 0x00000001418A7498
void sub_00000001406F87B0(Item*); // 0x00000001406F87B0
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
using FreeHook_1406FD790=void(*)(void*);
extern FreeHook_1406FD790 g_0000000141E09438; // 0x0000000141E09438
// Non-original selected readonly volatile table snapshot preserves observed table-before-lock read order; names inferred, preserves observed optional lock and original early return behavior, table reload after destruction/free.
// 0x00000001406F6EC0
void sub_00000001406F6EC0(unsigned short index){if(g_0000000141CEDCD8)AcquireSRWLockExclusive(g_0000000141CEDCD8);if(2048>index){if(g_00000001418A7498[index]){sub_00000001406F87B0(g_00000001418A7498[index]);auto item=g_00000001418A7498[index];if(g_0000000141E09438)g_0000000141E09438(item);else sub_0000000140B3AC60()->Free(item);auto table=*reinterpret_cast<Item**volatile const*>(&g_00000001418A7498);auto lock=g_0000000141CEDCD8;table[index]=nullptr;if(lock)ReleaseSRWLockExclusive(lock);}}}



