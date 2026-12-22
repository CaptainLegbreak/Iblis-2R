extern void* try_get_function(int, const char*, const int*, const int*); // 0x0000000141597B98
extern const char g_1415E70D0[]; // 0x00000001415E70D0
extern const int g_1415EEE90[]; // 0x00000001415EEE90
extern const int g_1415EEE98[]; // 0x00000001415EEE98
// 0x0000000141598604
bool __acrt_can_use_vista_locale_apis()
{
    return try_get_function(1, g_1415E70D0, g_1415EEE90, g_1415EEE98) != nullptr;
}
