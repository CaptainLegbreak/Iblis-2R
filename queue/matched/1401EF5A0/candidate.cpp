// The UISwitcherPanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_0000000141721088[];   // 0x0000000141721088

struct UISwitcherPanel_00000001401EF5A0 : EnumType_000000014014D5A0
{
    UISwitcherPanel_00000001401EF5A0(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141721088;
    }
    ~UISwitcherPanel_00000001401EF5A0()
    {
        pVtbl = g_0000000141721088;
    }
};

// A property a layout file can set: where it is in the object and its type.
struct PropertySize_1401F0850
{
    int nSize;                              // 0x00
    int nCountSize;                         // 0x04
    long long nCountOffset;                 // 0x08
};
struct Property_1401F0850
{
    const char* szName;                     // 0x00
    int nKind;                              // 0x08
    unsigned long long nOffset;             // 0x10
    const void* pType;                      // 0x18
    PropertySize_1401F0850 tSize;           // 0x20
};

// The first property's name (and what is 0 before its type) is on a zero-filled page of the image, so it isn't known.
// 0x00000001401EF5A0
EnumType_000000014014D5A0* sub_00000001401EF5A0()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_0000000140665A70((const char*)("UI"))), { 4, 8, 0x188 } },
        { "interruptablePanels", 5, 0x18C, (const void*)((long long)sub_0000000140665A70((const char*)("UI"))), { 4, 8, 0x1AC } },
        { "rememberLastPanel", 1, 0x1B4, nullptr, { 1, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static UISwitcherPanel_00000001401EF5A0 s_tType("UISwitcherPanel", ((long long)sub_0000000140665A70((const char*)("Panel"))), s_aProperties);
    return &s_tType;
}
