// Constructs the global enum type object g_0000000142060EC8 named "ControllerAction" and returns it.
struct EnumType_00000001406A4EE0 { const void* const* pVtable; };
void EnumType_000000014014D5A0(void* pObject, const char* szName, void* pFirst, void* pSecond);   // 0x00000001406655A0
extern const void* const g_0000000141744210[];   // 0x0000000141744210
extern char g_0000000142060EC8[];   // 0x0000000142060EC8
// iblis: differs this unit constructs the object in place, so it declares the object type instead of char[]

// 0x00000001406A4EE0
EnumType_00000001406A4EE0* sub_00000001406A4EE0()
{
    EnumType_000000014014D5A0((EnumType_00000001406A4EE0*)g_0000000142060EC8, "ControllerAction", nullptr, nullptr);
    (*(EnumType_00000001406A4EE0*)g_0000000142060EC8).pVtable = g_0000000141744210;
    return ((EnumType_00000001406A4EE0*)g_0000000142060EC8);
}
