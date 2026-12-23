// The KeyBindingItemWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_000000014179BA40[];   // 0x000000014179BA40

struct KeyBindingItemWidget_0000000140D0AE10 : EnumType_000000014014D5A0
{
    KeyBindingItemWidget_0000000140D0AE10(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_000000014179BA40;
    }
    ~KeyBindingItemWidget_0000000140D0AE10()
    {
        pVtbl = g_000000014179BA40;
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
// 0x0000000140D0AE10
EnumType_000000014014D5A0* sub_0000000140D0AE10()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_0000000140665A70((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { "boundColor", 4, 0x568, (const void*)((long long)sub_0000000140665A70((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { "unboundColor", 4, 0x578, (const void*)((long long)sub_0000000140665A70((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { "allUnboundColor", 4, 0x588, (const void*)((long long)sub_0000000140665A70((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { "blinkOnSeconds", 2, 0x598, nullptr, { 4, -1, -1 } },
        { "blinkOffSeconds", 2, 0x59C, nullptr, { 4, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static KeyBindingItemWidget_0000000140D0AE10 s_tType("KeyBindingItemWidget", ((long long)sub_0000000140665A70((const char*)("FocusableWidget"))), s_aProperties);
    return &s_tType;
}
