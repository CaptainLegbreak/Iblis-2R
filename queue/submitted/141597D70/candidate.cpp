typedef int (*FnPtr_141597D70)(void*, void*);
void* try_get_function(int, const char*, const int*, const int*);   // 0x0000000141597b98
extern FnPtr_141597D70 sub_00000001415DD268;   // 0x00000001415DD268
// iblis: differs guard dispatch tail call needs the callee prototype
extern const int g_00000001415EEFB0;   // 0x00000001415EEFB0
extern const int g_00000001415EEFB4;   // 0x00000001415EEFB4
// 0x0000000141597D70
int __acrt_AppPolicyGetProcessTerminationMethodInternal(void* policy)
{
    if (try_get_function(0x1c, "AppPolicyGetProcessTerminationMethod", &g_00000001415EEFB0, &g_00000001415EEFB4))
        return sub_00000001415DD268((void*)-6, policy);
    return (int)0xC0000225;
}
