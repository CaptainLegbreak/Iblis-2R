extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void*);extern "C" int __cdecl atexit(void(__cdecl*)());
void sub_00000001415B9BA0(); // 0x1415B9BA0
struct Registry_1407C0DC0{void*lock;unsigned long long*data;unsigned long long count,capacity;unsigned long long buffer[3];};extern Registry_1407C0DC0 g_0000000142067C98; // 0x142067C98
// non-original: initializer token expresses existing global object's guarded construction; existing observed atexit thunk retained.
struct Initializer_1407C0DC0{__forceinline Initializer_1407C0DC0(){InitializeSRWLock(&g_0000000142067C98.lock);g_0000000142067C98.count=0;g_0000000142067C98.data=g_0000000142067C98.buffer;g_0000000142067C98.capacity=0x8000000000000003ull;atexit(sub_00000001415B9BA0);}};
// 0x1407C0DC0
Registry_1407C0DC0*sub_00000001407C0DC0(){static Initializer_1407C0DC0 initialize;return &g_0000000142067C98;}
