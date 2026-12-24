// Constructs the global "EINVBODYLOC" key entry in place (base constructor, then the derived vtable) and returns it.

struct KeyEntry
{
    const void* pVTable;    // 0x00
    const char* szName;     // 0x08
};

void EnumType_0000000140122310(void* pThis, const char* szName, void* p3, void* p4);   // 0x00000001405F5C60
extern const void* const g_0000000141657528[];   // 0x0000000141657528
extern KeyEntry g_0000000141F71ED0;   // 0x0000000141F71ED0

// 0x0000000140637F20
KeyEntry* sub_0000000140637F20()
{
    EnumType_0000000140122310((void*)&g_0000000141F71ED0, "EINVBODYLOC", nullptr, nullptr);
    g_0000000141F71ED0.pVTable = g_0000000141657528;
    return &g_0000000141F71ED0;
}
