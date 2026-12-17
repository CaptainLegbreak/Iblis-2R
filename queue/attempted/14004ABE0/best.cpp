#include <initializer_list>
struct Entry{int key;void*value;};
extern void* g_0000000141D1EC18; // 0x0000000141D1EC18
extern void* g_0000000141D1EC10; // 0x0000000141D1EC10
extern char g_0000000141E560F0[]; // 0x0000000141E560F0
void sub_0000000140C35540(void*,std::initializer_list<Entry>); // 0x0000000140C35540
void sub_00000001415C6400(); // 0x00000001415C6400
extern "C" int __cdecl atexit(void(__cdecl*)());
// Non-original key/pointer initializer-list view, observed five entries0/1/2/3/5 and actual destructor thunk address.
// 0x000000014004ABE0
void sub_000000014004ABE0(){std::initializer_list<Entry> values={{0,g_0000000141D1EC18},{1,g_0000000141D1EC18},{2,g_0000000141D1EC18},{3,g_0000000141D1EC18},{5,g_0000000141D1EC10}};sub_0000000140C35540(g_0000000141E560F0,values);atexit(sub_00000001415C6400);}

