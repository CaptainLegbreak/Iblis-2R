void EnumType_000000014014D5A0(void* pObject, const char* pName, void* pArg2, void* pArg3);   // 0x00000001406655A0
extern char g_0000000142061838[];   // 0x0000000142061838
extern const void* const g_0000000141743FA8[];   // 0x0000000141743FA8

// 0x00000001406A36E0
char* sub_00000001406A36E0()
{
    EnumType_000000014014D5A0(g_0000000142061838, "SkillSelectButtonSide", nullptr, nullptr);
    *reinterpret_cast<const void* const**>(g_0000000142061838) = g_0000000141743FA8;
    return g_0000000142061838;
}
