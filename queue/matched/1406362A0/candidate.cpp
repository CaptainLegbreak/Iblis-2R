// Constructs the global enum type object g_0000000141F73540 named "PLAYER_CLASS" and returns it.
struct EnumType_00000001406362A0 { const void* const* pVtable; };
void EnumType_0000000140122310(void* pObject, const char* szName, void* pFirst, void* pSecond);   // 0x00000001405F5C60
extern const void* const g_00000001416573D8[];   // 0x00000001416573D8
extern EnumType_00000001406362A0 g_0000000141F73540;   // 0x0000000141F73540

// 0x00000001406362A0
EnumType_00000001406362A0* sub_00000001406362A0()
{
    EnumType_0000000140122310(&g_0000000141F73540, "PLAYER_CLASS", nullptr, nullptr);
    g_0000000141F73540.pVtable = g_00000001416573D8;
    return &g_0000000141F73540;
}
