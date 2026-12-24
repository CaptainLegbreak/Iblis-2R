void EnumType_0000000140122310(void* pObject, const char* pName, void* pArg2, void* pArg3);   // 0x00000001405F5C60
extern char g_0000000141F71440[];   // 0x0000000141F71440
extern const void* const g_0000000141657288[];   // 0x0000000141657288

// 0x0000000140634B20
char* sub_0000000140634B20()
{
    EnumType_0000000140122310(g_0000000141F71440, "AttributeBallType", nullptr, nullptr);
    *reinterpret_cast<const void* const**>(g_0000000141F71440) = g_0000000141657288;
    return g_0000000141F71440;
}
