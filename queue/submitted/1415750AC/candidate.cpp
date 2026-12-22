typedef unsigned long (*FnPtr_1415750AC)(void*);
void* try_get_function(int, const char*, const int*, const int*);   // 0x0000000141574f60
extern FnPtr_1415750AC sub_00000001415DD268;   // 0x00000001415DD268
// iblis: differs guard dispatch tail call needs the callee prototype
extern const int g_00000001415E93D0;   // 0x00000001415E93D0
extern const int g_00000001415E93D8;   // 0x00000001415E93D8
extern "C" __declspec(dllimport) unsigned long __stdcall TlsAlloc();
// 0x00000001415750AC
unsigned long __vcrt_FlsAlloc(void* callback)
{
    if (try_get_function(0, "FlsAlloc", &g_00000001415E93D0, &g_00000001415E93D8))
        return sub_00000001415DD268(callback);
    return TlsAlloc();
}
