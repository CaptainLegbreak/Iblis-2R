// Constructs the global enum type object g_0000000142060838 named "ListDirection" and returns it.
struct EnumType_00000001406A5D60 { const void* const* pVtable; };
void EnumType_000000014014D5A0(void* pObject, const char* szName, void* pFirst, void* pSecond);   // 0x00000001406655A0
extern const void* const g_00000001417442B8[];   // 0x00000001417442B8
extern char g_0000000142060838[];   // 0x0000000142060838
// iblis: differs this unit constructs the object in place, so it declares the object type instead of char[]

// 0x00000001406A5D60
EnumType_00000001406A5D60* sub_00000001406A5D60()
{
    EnumType_000000014014D5A0((EnumType_00000001406A5D60*)g_0000000142060838, "ListDirection", nullptr, nullptr);
    (*(EnumType_00000001406A5D60*)g_0000000142060838).pVtable = g_00000001417442B8;
    return ((EnumType_00000001406A5D60*)g_0000000142060838);
}
