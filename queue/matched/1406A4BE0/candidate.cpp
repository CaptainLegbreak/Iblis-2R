// Constructs the global enum type object g_0000000142060640 named "TabBarSizing" and returns it.
struct EnumType_00000001406A4BE0 { const void* const* pVtable; };
void EnumType_000000014014D5A0(void* pObject, const char* szName, void* pFirst, void* pSecond);   // 0x00000001406655A0
extern const void* const g_00000001417440F8[];   // 0x00000001417440F8
extern char g_0000000142060640[];   // 0x0000000142060640
// iblis: differs this unit constructs the object in place, so it declares the object type instead of char[]

// 0x00000001406A4BE0
EnumType_00000001406A4BE0* sub_00000001406A4BE0()
{
    EnumType_000000014014D5A0((EnumType_00000001406A4BE0*)g_0000000142060640, "TabBarSizing", nullptr, nullptr);
    (*(EnumType_00000001406A4BE0*)g_0000000142060640).pVtable = g_00000001417440F8;
    return ((EnumType_00000001406A4BE0*)g_0000000142060640);
}
