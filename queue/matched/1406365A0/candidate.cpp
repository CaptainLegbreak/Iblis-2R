// Constructs the global enum type object g_0000000141F71480 named "ListDirection" and returns it.
struct EnumType_00000001406365A0 { const void* const* pVtable; };
void EnumType_0000000140122310(void* pObject, const char* szName, void* pFirst, void* pSecond);   // 0x00000001405F5C60
extern const void* const g_00000001416576E8[];   // 0x00000001416576E8
extern EnumType_00000001406365A0 g_0000000141F71480;   // 0x0000000141F71480

// 0x00000001406365A0
EnumType_00000001406365A0* sub_00000001406365A0()
{
    EnumType_0000000140122310(&g_0000000141F71480, "ListDirection", nullptr, nullptr);
    g_0000000141F71480.pVtable = g_00000001416576E8;
    return &g_0000000141F71480;
}
