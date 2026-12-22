extern void* try_get_function(int, const char*, const int*, const int*); // 0x0000000141597B98
extern const int g_1415EEF98[]; // 0x00000001415EEF98
extern const int g_1415EEF9C[]; // 0x00000001415EEF9C
extern void sub_00000001415DD268(); // ??? 
// 0x00000001415985D0
void sub_00000001415985D0()
{
    if (try_get_function(0x1b, "RoUninitialize", g_1415EEF98, g_1415EEF9C))
        sub_00000001415DD268();
}
