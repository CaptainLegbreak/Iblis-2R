typedef int (*FnPtr_1415750F4)(unsigned long);
void* try_get_function(int, const char*, const int*, const int*);   // 0x0000000141574f60
extern FnPtr_1415750F4 sub_00000001415DD268;   // 0x00000001415DD268
// iblis: differs guard dispatch tail call needs the callee prototype
extern const int g_00000001415E93D8;   // 0x00000001415E93D8
extern const int g_00000001415E93E0;   // 0x00000001415E93E0
extern "C" __declspec(dllimport) int __stdcall TlsFree(unsigned long);
// 0x00000001415750F4
int __vcrt_FlsFree(unsigned long index)
{
    if (try_get_function(1, "FlsFree", &g_00000001415E93D8, &g_00000001415E93E0))
        return sub_00000001415DD268(index);
    return TlsFree(index);
}
