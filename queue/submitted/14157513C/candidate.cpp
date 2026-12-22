typedef void* (*FnPtr_14157513C)(unsigned long);
void* try_get_function(int, const char*, const int*, const int*);   // 0x0000000141574f60
extern FnPtr_14157513C sub_00000001415DD268;   // 0x00000001415DD268
// iblis: differs guard dispatch tail call needs the callee prototype
extern const int g_00000001415E93E0;   // 0x00000001415E93E0
extern const int g_00000001415E93E8;   // 0x00000001415E93E8
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
// 0x000000014157513C
void* __vcrt_FlsGetValue(unsigned long index)
{
    if (try_get_function(2, "FlsGetValue", &g_00000001415E93E0, &g_00000001415E93E8))
        return sub_00000001415DD268(index);
    return TlsGetValue(index);
}
