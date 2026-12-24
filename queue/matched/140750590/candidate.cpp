extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void*);extern "C" int __cdecl atexit(void(__cdecl*)());
void sub_000000014152B400(); // 0x14152B400
struct Registry_140750590{void*lock;unsigned long long*data;unsigned long long count,capacity;unsigned long long buffer[3];};extern Registry_140750590 g_0000000141F786A8; // 0x141F786A8
// non-original: initializer token expresses existing global object's guarded construction; existing observed atexit thunk retained.
struct Initializer_140750590{__forceinline Initializer_140750590(){InitializeSRWLock(&g_0000000141F786A8.lock);g_0000000141F786A8.count=0;g_0000000141F786A8.data=g_0000000141F786A8.buffer;g_0000000141F786A8.capacity=0x8000000000000003ull;atexit(sub_000000014152B400);}};
// 0x140750590
Registry_140750590*sub_0000000140750590(){static Initializer_140750590 initialize;return &g_0000000141F786A8;}
