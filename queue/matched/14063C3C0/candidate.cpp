extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void*);
extern "C" int __cdecl atexit(void(__cdecl*)());
void sub_0000000141529C70(); // 0x0000000141529C70
struct Registry_14063C3C0 { void* lock; unsigned long long capacity,count; void* data; float scale; };
extern Registry_14063C3C0 g_0000000141F73648; // 0x0000000141F73648
// non-original: initializer token models construction of the existing global and observed atexit thunk.
struct Initializer_14063C3C0 { __forceinline Initializer_14063C3C0(){
 InitializeSRWLock(&g_0000000141F73648.lock);
 g_0000000141F73648.scale=1.0f; g_0000000141F73648.data=nullptr;
 g_0000000141F73648.count=0; g_0000000141F73648.capacity=8;
 atexit(sub_0000000141529C70);
} };
// 0x000000014063C3C0
Registry_14063C3C0* sub_000000014063C3C0(){static Initializer_14063C3C0 token;return &g_0000000141F73648;}
