void EnumType_000000014014D5A0(void* pObject, const char* pName, void* pArg2, void* pArg3);   // 0x00000001406655A0
extern char g_00000001420626A0[];   // 0x00000001420626A0
extern const void* const g_0000000141743E20[];   // 0x0000000141743E20

// 0x00000001406A42E0
char* sub_00000001406A42E0()
{
    EnumType_000000014014D5A0(g_00000001420626A0, "AttributeBallType", nullptr, nullptr);
    *reinterpret_cast<const void* const**>(g_00000001420626A0) = g_0000000141743E20;
    return g_00000001420626A0;
}
