void EnumType_000000014014D5A0(void* pObject, const char* pName, void* pArg2, void* pArg3);   // 0x00000001406655A0
extern char g_00000001420608B8[];   // 0x00000001420608B8
extern const void* const g_0000000141744248[];   // 0x0000000141744248

// 0x00000001406A3CE0
char* sub_00000001406A3CE0()
{
    EnumType_000000014014D5A0(g_00000001420608B8, "LevelUpType", nullptr, nullptr);
    *reinterpret_cast<const void* const**>(g_00000001420608B8) = g_0000000141744248;
    return g_00000001420608B8;
}
