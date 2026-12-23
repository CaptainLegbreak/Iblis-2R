// Constructs the global enum type object g_0000000142061D60 named "ChatDataSource" and returns it.
struct EnumType_00000001406A6E20 { const void* const* pVtable; };
void EnumType_000000014014D5A0(void* pObject, const char* szName, void* pFirst, void* pSecond);   // 0x00000001406655A0
extern const void* const g_0000000141743B48[];   // 0x0000000141743B48
extern char g_0000000142061D60[];   // 0x0000000142061D60
// iblis: differs this unit constructs the object in place, so it declares the object type instead of char[]

// 0x00000001406A6E20
EnumType_00000001406A6E20* sub_00000001406A6E20()
{
    EnumType_000000014014D5A0((EnumType_00000001406A6E20*)g_0000000142061D60, "ChatDataSource", nullptr, nullptr);
    (*(EnumType_00000001406A6E20*)g_0000000142061D60).pVtable = g_0000000141743B48;
    return ((EnumType_00000001406A6E20*)g_0000000142061D60);
}
