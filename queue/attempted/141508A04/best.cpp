typedef int (*FnPtr_141508A04)();
void* try_get_function(int, const char*, const int*, const int*);
extern FnPtr_141508A04 sub_000000014154F230;   // 0x000000014154F230
extern const int g_0000000141560F08;   // 0x0000000141560F08
extern const int g_0000000141560F0C;   // 0x0000000141560F0C
// 0x0000000141508A04
void __acrt_RoUninitialize()
{
    if (try_get_function(0x1b, "RoUninitialize", &g_0000000141560F08, &g_0000000141560F0C))
        sub_000000014154F230();
}
