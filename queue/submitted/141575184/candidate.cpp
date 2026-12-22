// iblis: opt:s
typedef int (*FnPtr_141575184)(unsigned long, void*);
void* try_get_function(int, const char*, const int*, const int*);   // 0x0000000141574f60
extern FnPtr_141575184 sub_00000001415DD268;   // 0x00000001415DD268
// iblis: differs guard dispatch call needs the callee prototype
extern const int g_00000001415E93E8;   // 0x00000001415E93E8
extern const int g_00000001415E93F0;   // 0x00000001415E93F0
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long, void*);
// 0x0000000141575184
int __vcrt_FlsSetValue(unsigned long index, void* value)
{
    int result;
    if (try_get_function(3, "FlsSetValue", &g_00000001415E93E8, &g_00000001415E93F0))
        result = sub_00000001415DD268(index, value);
    else
        result = TlsSetValue(index, value);
    return result;
}
