extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void*);
extern "C" int __cdecl atexit(void(__cdecl*)());
void sub_00000001415B83E0(); // 0x00000001415B83E0
struct Registry_1406ABB80 { void* lock; unsigned long long capacity,count; void* data; float scale; };
extern Registry_1406ABB80 g_0000000142062A18; // 0x0000000142062A18
// non-original: initializer token models construction of the existing global and observed atexit thunk.
struct Initializer_1406ABB80 { __forceinline Initializer_1406ABB80(){
 InitializeSRWLock(&g_0000000142062A18.lock);
 g_0000000142062A18.scale=1.0f; g_0000000142062A18.data=nullptr;
 g_0000000142062A18.count=0; g_0000000142062A18.capacity=8;
 atexit(sub_00000001415B83E0);
} };
// 0x00000001406ABB80
Registry_1406ABB80* sub_00000001406ABB80(){static Initializer_1406ABB80 token;return &g_0000000142062A18;}
