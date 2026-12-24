void EnumType_0000000140122310(void* pObject, const char* pName, void* pArg2, void* pArg3);   // 0x00000001405F5C60
extern char g_0000000141F70ED0[];   // 0x0000000141F70ED0
extern const void* const g_0000000141657560[];   // 0x0000000141657560

// 0x0000000140635120
char* sub_0000000140635120()
{
    EnumType_0000000140122310(g_0000000141F70ED0, "TableCellAlignment::Vertical", nullptr, nullptr);
    *reinterpret_cast<const void* const**>(g_0000000141F70ED0) = g_0000000141657560;
    return g_0000000141F70ED0;
}
