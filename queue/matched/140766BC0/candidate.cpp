struct RTL_SRWLOCK{void*Ptr;};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK*);
extern RTL_SRWLOCK* g_0000000141DDCEE8; // 0x0000000141DDCEE8
struct Item;
extern Item** g_00000001419966F8; // 0x00000001419966F8
void sub_00000001407684B0(Item*); // 0x00000001407684B0
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
using FreeHook_14076D490=void(*)(void*);
extern FreeHook_14076D490 g_0000000141EF86A0; // 0x0000000141EF86A0
// Non-original selected readonly volatile table snapshot preserves observed table-before-lock read order; names inferred, preserves observed optional lock and original early return behavior, table reload after destruction/free.
// 0x0000000140766BC0
void sub_0000000140766BC0(unsigned short index){if(g_0000000141DDCEE8)AcquireSRWLockExclusive(g_0000000141DDCEE8);if(2048>index){if(g_00000001419966F8[index]){sub_00000001407684B0(g_00000001419966F8[index]);auto item=g_00000001419966F8[index];if(g_0000000141EF86A0)g_0000000141EF86A0(item);else sub_0000000140BB4BD0()->Free(item);auto table=*reinterpret_cast<Item**volatile const*>(&g_00000001419966F8);auto lock=g_0000000141DDCEE8;table[index]=nullptr;if(lock)ReleaseSRWLockExclusive(lock);}}}



