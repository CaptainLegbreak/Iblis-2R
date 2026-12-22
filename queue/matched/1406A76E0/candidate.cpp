// Constructs the global "EINVBODYLOC" key entry in place (base constructor, then the derived vtable) and returns it.

struct KeyEntry
{
    const void* pVTable;    // 0x00
    const char* szName;     // 0x08
};

void EnumType_000000014014D5A0(KeyEntry* pEntry, const char* szName, void* pFirst, void* pSecond);   // 0x00000001406655A0
extern const void* const g_0000000141744088[];   // 0x0000000141744088
extern KeyEntry g_0000000142061BF8;   // 0x0000000142061BF8
// iblis: differs the object is a key entry whose vtable this function stores; the char[] declaration is the generated destructor's untyped one

// 0x00000001406A76E0
KeyEntry* sub_00000001406A76E0()
{
    EnumType_000000014014D5A0(&g_0000000142061BF8, "EINVBODYLOC", nullptr, nullptr);
    g_0000000142061BF8.pVTable = g_0000000141744088;
    return &g_0000000142061BF8;
}
