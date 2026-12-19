void EnumType_000000014014D5A0(void* pObject, const char* pName, void* pArg2, void* pArg3);   // 0x00000001406655A0
extern char g_0000000142060860[];   // 0x0000000142060860
extern const void* const g_0000000141743D78[];   // 0x0000000141743D78

// 0x00000001406A45E0
char* sub_00000001406A45E0()
{
    EnumType_000000014014D5A0(g_0000000142060860, "TableCellAlignment::Horizontal", nullptr, nullptr);
    *reinterpret_cast<const void* const**>(g_0000000142060860) = g_0000000141743D78;
    return g_0000000142060860;
}
