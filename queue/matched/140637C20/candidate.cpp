// Constructs the global "ECMD" key entry in place (base constructor, then the derived vtable) and returns it.

struct KeyEntry
{
    const void* pVTable;    // 0x00
    const char* szName;     // 0x08
};

void EnumType_0000000140122310(void* pThis, const char* szName, void* p3, void* p4);   // 0x00000001405F5C60
extern const void* const g_0000000141657480[];   // 0x0000000141657480
extern KeyEntry g_0000000141F725A0;   // 0x0000000141F725A0

// 0x0000000140637C20
KeyEntry* sub_0000000140637C20()
{
    EnumType_0000000140122310((void*)&g_0000000141F725A0, "ECMD", nullptr, nullptr);
    g_0000000141F725A0.pVTable = g_0000000141657480;
    return &g_0000000141F725A0;
}
