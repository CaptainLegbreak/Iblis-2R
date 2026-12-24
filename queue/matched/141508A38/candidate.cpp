extern void* try_get_function(int, const char*, const int*, const int*); // 0x0000000141507FCC
extern const int g_141560E00[]; // 0x0000000141560E00
extern const int g_141560E08[]; // 0x0000000141560E08
// 0x0000000141508A38
bool __acrt_can_use_vista_locale_apis()
{
    return try_get_function(1, "CompareStringEx", g_141560E00, g_141560E08) != nullptr;
}
