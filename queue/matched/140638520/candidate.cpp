// Constructs the global "CONTROLLERKEY" key entry in place (base constructor, then the derived vtable) and returns it.

struct KeyEntry
{
    const void* pVTable;    // 0x00
    const char* szName;     // 0x08
};

void EnumType_0000000140122310(void* pThis, const char* szName, void* p3, void* p4);   // 0x00000001405F5C60
extern const void* const g_00000001416570C8[];   // 0x00000001416570C8
extern KeyEntry g_0000000141F71058;   // 0x0000000141F71058

// 0x0000000140638520
KeyEntry* sub_0000000140638520()
{
    EnumType_0000000140122310((void*)&g_0000000141F71058, "CONTROLLERKEY", nullptr, nullptr);
    g_0000000141F71058.pVTable = g_00000001416570C8;
    return &g_0000000141F71058;
}
