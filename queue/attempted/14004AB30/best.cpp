#include <initializer_list>
struct Entry{int key;void*value;};
extern void* g_0000000141D1EC18; // 0x0000000141D1EC18
extern void* g_0000000141C2FA40; // 0x0000000141C2FA40
extern char g_0000000141D66D48[]; // 0x0000000141D66D48
void sub_0000000140BBA530(void*,std::initializer_list<Entry>); // 0x0000000140BBA530
void sub_0000000141537C60(); // 0x0000000141537C60
extern "C" int __cdecl atexit(void(__cdecl*)());
// Non-original key/pointer initializer-list view, observed five entries0/1/2/3/5 and actual destructor thunk address.
// 0x000000014004AB30
void sub_000000014004AB30(){std::initializer_list<Entry> values={{0,g_0000000141D1EC18},{1,g_0000000141D1EC18},{2,g_0000000141D1EC18},{3,g_0000000141D1EC18},{5,g_0000000141C2FA40}};sub_0000000140BBA530(g_0000000141D66D48,values);atexit(sub_0000000141537C60);}

