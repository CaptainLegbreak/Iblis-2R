// Constructs the global enum type object g_0000000141F71288 named "TabBarSizing" and returns it.
struct EnumType_0000000140635420 { const void* const* pVtable; };
void EnumType_0000000140122310(void* pObject, const char* szName, void* pFirst, void* pSecond);   // 0x00000001405F5C60
extern const void* const g_00000001416574B8[];   // 0x00000001416574B8
extern EnumType_0000000140635420 g_0000000141F71288;   // 0x0000000141F71288

// 0x0000000140635420
EnumType_0000000140635420* sub_0000000140635420()
{
    EnumType_0000000140122310(&g_0000000141F71288, "TabBarSizing", nullptr, nullptr);
    g_0000000141F71288.pVtable = g_00000001416574B8;
    return &g_0000000141F71288;
}
