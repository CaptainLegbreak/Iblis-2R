typedef int (*FnPtr_141598008)(unsigned long);
void* try_get_function(int, const char*, const int*, const int*);   // 0x0000000141597b98
extern FnPtr_141598008 sub_00000001415DD268;   // 0x00000001415DD268
// iblis: differs guard dispatch tail call needs the callee prototype
extern const int g_00000001415EEEC0;   // 0x00000001415EEEC0
extern const int g_00000001415EEEC8;   // 0x00000001415EEEC8
extern "C" __declspec(dllimport) int __stdcall TlsFree(unsigned long);
// 0x0000000141598008
int __acrt_FlsFree(unsigned long index)
{
    if (try_get_function(4, "FlsFree", &g_00000001415EEEC0, &g_00000001415EEEC8))
        return sub_00000001415DD268(index);
    return TlsFree(index);
}
