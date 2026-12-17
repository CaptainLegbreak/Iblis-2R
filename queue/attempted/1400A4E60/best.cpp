#include <cstdlib>
extern char g_0000000141F743F0[]; // 0x0000000141F743F0
extern const char g_0000000141719FC8[]; // 0x0000000141719FC8
extern const char g_000000014171A5A0[]; // 0x000000014171A5A0
void sub_00000001406CD320(); // 0x00000001406CD320
void sub_00000001415AE2F0(); // 0x00000001415AE2F0
struct Callback{const void* vptr;void(*function)();};
void* Setting_00000001400A4060(void*,const char*,Callback*); // 0x00000001400A3CB0
// iblis: differs explicit observed in-place entry and actual two-word inline callable object, original high-level payload identity unknown.
// non-original: initializer token models observed global setting construction and actual cleanup registration.
struct InitToken{InitToken(){Callback callback;callback.function=sub_00000001406CD320;callback.vptr=g_0000000141719FC8;Setting_00000001400A4060(g_0000000141F743F0,"Blended Shadows",&callback);*reinterpret_cast<const void**>(g_0000000141F743F0)=g_000000014171A5A0;std::atexit(sub_00000001415AE2F0);}};
// 0x00000001400A4E60
void* sub_00000001400A4E60(){static InitToken init;return g_0000000141F743F0;}

