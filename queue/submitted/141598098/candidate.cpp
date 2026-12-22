// iblis: opt:s
typedef int (*FnPtr_141598098)(unsigned long, void*);
void* try_get_function(int, const char*, const int*, const int*);   // 0x0000000141597b98
extern FnPtr_141598098 sub_00000001415DD268;   // 0x00000001415DD268
// iblis: differs guard dispatch call needs the callee prototype
extern const int g_00000001415EEED0;   // 0x00000001415EEED0
extern const int g_00000001415EEED8;   // 0x00000001415EEED8
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long, void*);
// 0x0000000141598098
int __acrt_FlsSetValue(unsigned long index, void* value)
{
    int result;
    if (try_get_function(6, "FlsSetValue", &g_00000001415EEED0, &g_00000001415EEED8))
        result = sub_00000001415DD268(index, value);
    else
        result = TlsSetValue(index, value);
    return result;
}
