void EnumType_0000000140122310(void* pObject, const char* pName, void* pArg2, void* pArg3);   // 0x00000001405F5C60
extern char g_0000000141F71DB8[];   // 0x0000000141F71DB8
extern const void* const g_0000000141657448[];   // 0x0000000141657448

// 0x0000000140633F20
char* sub_0000000140633F20()
{
    EnumType_0000000140122310(g_0000000141F71DB8, "SkillSelectButtonSide", nullptr, nullptr);
    *reinterpret_cast<const void* const**>(g_0000000141F71DB8) = g_0000000141657448;
    return g_0000000141F71DB8;
}
