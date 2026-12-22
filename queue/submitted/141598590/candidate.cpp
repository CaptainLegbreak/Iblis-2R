typedef int (*FnPtr_141598590)(int);
void* try_get_function(int, const char*, const int*, const int*);   // 0x0000000141597b98
extern FnPtr_141598590 sub_00000001415DD268;   // 0x00000001415DD268
// iblis: differs return type and parameter are needed for the tail call through the guard dispatch slot
extern const int g_00000001415EEF84;   // 0x00000001415EEF84
// 0x0000000141598590
int __acrt_RoInitialize(int initType)
{
    if (try_get_function(0x1a, "RoInitialize", &g_00000001415EEF84, reinterpret_cast<const int*>("RoInitialize")))
        return sub_00000001415DD268(initType);
    return 0;
}
