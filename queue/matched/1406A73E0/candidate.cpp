// Constructs the global "ECMD" key entry in place (base constructor, then the derived vtable) and returns it.

struct KeyEntry
{
    const void* pVTable;    // 0x00
    const char* szName;     // 0x08
};

void EnumType_000000014014D5A0(void* pThis, const char* szName, void* p3, void* p4);   // 0x00000001406655A0
extern const void* const g_0000000141744050[];   // 0x0000000141744050
extern char g_00000001420619B0[];   // 0x00000001420619B0
// iblis: differs the object is a key entry whose vtable this function stores; the char[] declaration is the generated destructor's untyped one

// 0x00000001406A73E0
KeyEntry* sub_00000001406A73E0()
{
    EnumType_000000014014D5A0((void*)&g_00000001420619B0, "ECMD", nullptr, nullptr);
    (*(KeyEntry*)g_00000001420619B0).pVTable = g_0000000141744050;
    return ((KeyEntry*)g_00000001420619B0);
}
