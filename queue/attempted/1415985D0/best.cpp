typedef int (*FnPtr_1415985D0)();
void* try_get_function(int, const char*, const int*, const int*);
extern FnPtr_1415985D0 sub_00000001415DD268;   // 0x00000001415DD268
extern const int g_00000001415EEF98;   // 0x00000001415EEF98
extern const int g_00000001415EEF9C;   // 0x00000001415EEF9C
// 0x00000001415985D0
void __acrt_RoUninitialize()
{
    if (try_get_function(0x1b, "RoUninitialize", &g_00000001415EEF98, &g_00000001415EEF9C))
        sub_00000001415DD268();
}
