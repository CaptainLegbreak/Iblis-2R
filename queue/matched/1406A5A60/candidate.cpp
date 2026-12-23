// Constructs the global enum type object g_00000001420627B0 named "PLAYER_CLASS" and returns it.
struct EnumType_00000001406A5A60 { const void* const* pVtable; };
void EnumType_000000014014D5A0(void* pObject, const char* szName, void* pFirst, void* pSecond);   // 0x00000001406655A0
extern const void* const g_0000000141744018[];   // 0x0000000141744018
extern char g_00000001420627B0[];   // 0x00000001420627B0
// iblis: differs this unit constructs the object in place, so it declares the object type instead of char[]

// 0x00000001406A5A60
EnumType_00000001406A5A60* sub_00000001406A5A60()
{
    EnumType_000000014014D5A0((EnumType_00000001406A5A60*)g_00000001420627B0, "PLAYER_CLASS", nullptr, nullptr);
    (*(EnumType_00000001406A5A60*)g_00000001420627B0).pVtable = g_0000000141744018;
    return ((EnumType_00000001406A5A60*)g_00000001420627B0);
}
