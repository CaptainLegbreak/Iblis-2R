void EnumType_0000000140122310(void* pObject, const char* pName, void* pArg2, void* pArg3);   // 0x00000001405F5C60
extern char g_0000000141F72C80[];   // 0x0000000141F72C80
extern const void* const g_0000000141657170[];   // 0x0000000141657170

// 0x0000000140634220
char* sub_0000000140634220()
{
    EnumType_0000000140122310(g_0000000141F72C80, "FriendsListDataSource", nullptr, nullptr);
    *reinterpret_cast<const void* const**>(g_0000000141F72C80) = g_0000000141657170;
    return g_0000000141F72C80;
}
