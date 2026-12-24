void EnumType_0000000140122310(void* pObject, const char* pName, void* pArg2, void* pArg3);   // 0x00000001405F5C60
extern char g_0000000141F729E8[];   // 0x0000000141F729E8
extern const void* const g_0000000141657678[];   // 0x0000000141657678

// 0x0000000140634520
char* sub_0000000140634520()
{
    EnumType_0000000140122310(g_0000000141F729E8, "LevelUpType", nullptr, nullptr);
    *reinterpret_cast<const void* const**>(g_0000000141F729E8) = g_0000000141657678;
    return g_0000000141F729E8;
}
