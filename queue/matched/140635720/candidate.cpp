// Constructs the global enum type object g_0000000141F71AC8 named "ControllerAction" and returns it.
struct EnumType_0000000140635720 { const void* const* pVtable; };
void EnumType_0000000140122310(void* pObject, const char* szName, void* pFirst, void* pSecond);   // 0x00000001405F5C60
extern const void* const g_0000000141657640[];   // 0x0000000141657640
extern EnumType_0000000140635720 g_0000000141F71AC8;   // 0x0000000141F71AC8

// 0x0000000140635720
EnumType_0000000140635720* sub_0000000140635720()
{
    EnumType_0000000140122310(&g_0000000141F71AC8, "ControllerAction", nullptr, nullptr);
    g_0000000141F71AC8.pVtable = g_0000000141657640;
    return &g_0000000141F71AC8;
}
