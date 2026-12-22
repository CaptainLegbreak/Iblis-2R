typedef unsigned long (*FnPtr_141597FC0)(void*);
void* try_get_function(int, const char*, const int*, const int*);   // 0x0000000141597b98
extern FnPtr_141597FC0 sub_00000001415DD268;   // 0x00000001415DD268
// iblis: differs guard dispatch tail call needs the callee prototype
extern const int g_00000001415EEEB8;   // 0x00000001415EEEB8
extern const int g_00000001415EEEC0;   // 0x00000001415EEEC0
extern "C" __declspec(dllimport) unsigned long __stdcall TlsAlloc();
// 0x0000000141597FC0
unsigned long __acrt_FlsAlloc(void* callback)
{
    if (try_get_function(3, "FlsAlloc", &g_00000001415EEEB8, &g_00000001415EEEC0))
        return sub_00000001415DD268(callback);
    return TlsAlloc();
}
