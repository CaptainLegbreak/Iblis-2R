// iblis: opt:s
typedef int (*FnPtr_141598540)(const wchar_t*, int);
void* try_get_function(int, const char*, const int*, const int*);   // 0x0000000141597b98
extern FnPtr_141598540 sub_00000001415DD268;   // 0x00000001415DD268
// iblis: differs guard dispatch call needs the callee prototype
extern const int g_00000001415EEF68;   // 0x00000001415EEF68
extern const int g_00000001415EEF70;   // 0x00000001415EEF70
extern int __acrt_DownlevelLocaleNameToLCID(const wchar_t*);   // 0x00000001415A36D8
// 0x0000000141598540
int __acrt_LocaleNameToLCID(const wchar_t* localeName, int flags)
{
    int result;
    if (try_get_function(0x16, "LocaleNameToLCID", &g_00000001415EEF68, &g_00000001415EEF70))
        result = sub_00000001415DD268(localeName, flags);
    else
        result = __acrt_DownlevelLocaleNameToLCID(localeName);
    return result;
}
