// Constructs the global enum type object g_0000000141F70F40 named "ChatDataSource" and returns it.
struct EnumType_0000000140637660 { const void* const* pVtable; };
void EnumType_0000000140122310(void* pObject, const char* szName, void* pFirst, void* pSecond);   // 0x00000001405F5C60
extern const void* const g_0000000141656F40[];   // 0x0000000141656F40
extern EnumType_0000000140637660 g_0000000141F70F40;   // 0x0000000141F70F40

// 0x0000000140637660
EnumType_0000000140637660* sub_0000000140637660()
{
    EnumType_0000000140122310(&g_0000000141F70F40, "ChatDataSource", nullptr, nullptr);
    g_0000000141F70F40.pVtable = g_0000000141656F40;
    return &g_0000000141F70F40;
}
