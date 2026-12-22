typedef void* (*FnPtr_141598050)(unsigned long);
void* try_get_function(int, const char*, const int*, const int*);   // 0x0000000141597b98
extern FnPtr_141598050 sub_00000001415DD268;   // 0x00000001415DD268
// iblis: differs guard dispatch tail call needs the callee prototype
extern const int g_00000001415EEEC8;   // 0x00000001415EEEC8
extern const int g_00000001415EEED0;   // 0x00000001415EEED0
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
// 0x0000000141598050
void* __acrt_FlsGetValue(unsigned long index)
{
    if (try_get_function(5, "FlsGetValue", &g_00000001415EEEC8, &g_00000001415EEED0))
        return sub_00000001415DD268(index);
    return TlsGetValue(index);
}
