void EnumType_000000014014D5A0(void* pObject, const char* pName, void* pArg2, void* pArg3);   // 0x00000001406655A0
extern char g_0000000142060DD8[];   // 0x0000000142060DD8
extern const void* const g_0000000141743D08[];   // 0x0000000141743D08

// 0x00000001406A39E0
char* sub_00000001406A39E0()
{
    EnumType_000000014014D5A0(g_0000000142060DD8, "FriendsListDataSource", nullptr, nullptr);
    *reinterpret_cast<const void* const**>(g_0000000142060DD8) = g_0000000141743D08;
    return g_0000000142060DD8;
}
