typedef int (*FnPtr_141597DC0)(void*, void*);
void* try_get_function(int, const char*, const int*, const int*);   // 0x0000000141597b98
extern FnPtr_141597DC0 sub_00000001415DD268;   // 0x00000001415DD268
// iblis: differs guard dispatch tail call needs the callee prototype
extern const int g_00000001415EEFE0;   // 0x00000001415EEFE0
extern const int g_00000001415EEFE4;   // 0x00000001415EEFE4
// 0x0000000141597DC0
int __acrt_AppPolicyGetThreadInitializationTypeInternal(void* policy)
{
    if (try_get_function(0x1d, "AppPolicyGetThreadInitializationType", &g_00000001415EEFE0, &g_00000001415EEFE4))
        return sub_00000001415DD268((void*)-6, policy);
    return (int)0xC0000225;
}
