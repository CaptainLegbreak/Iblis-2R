// Constructs the global enum type object g_0000000141F72030 named "StackDirection" and returns it.
struct EnumType_0000000140635CE0 { const void* const* pVtable; };
void EnumType_0000000140122310(void* pObject, const char* szName, void* pFirst, void* pSecond);   // 0x00000001405F5C60
extern const void* const g_0000000141657330[];   // 0x0000000141657330
extern EnumType_0000000140635CE0 g_0000000141F72030;   // 0x0000000141F72030

// 0x0000000140635CE0
EnumType_0000000140635CE0* sub_0000000140635CE0()
{
    EnumType_0000000140122310(&g_0000000141F72030, "StackDirection", nullptr, nullptr);
    g_0000000141F72030.pVtable = g_0000000141657330;
    return &g_0000000141F72030;
}
