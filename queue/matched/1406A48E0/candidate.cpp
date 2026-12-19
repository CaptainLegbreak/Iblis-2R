void EnumType_000000014014D5A0(void* pObject, const char* pName, void* pArg2, void* pArg3);   // 0x00000001406655A0
extern char g_00000001420608E0[];   // 0x00000001420608E0
extern const void* const g_00000001417440C0[];   // 0x00000001417440C0

// 0x00000001406A48E0
char* sub_00000001406A48E0()
{
    EnumType_000000014014D5A0(g_00000001420608E0, "TableCellAlignment::Vertical", nullptr, nullptr);
    *reinterpret_cast<const void* const**>(g_00000001420608E0) = g_00000001417440C0;
    return g_00000001420608E0;
}
