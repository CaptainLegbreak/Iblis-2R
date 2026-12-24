// The KeyBindingPanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_00000001416ADB68[];   // 0x00000001416ADB68

struct KeyBindingPanel_0000000140C84CE0 : EnumType_0000000140122310
{
    KeyBindingPanel_0000000140C84CE0(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_00000001416ADB68;
    }
    ~KeyBindingPanel_0000000140C84CE0()
    {
        pVtbl = g_00000001416ADB68;
    }
};

// A property a layout file can set: where it is in the object and its type.
struct PropertySize_1401AE120
{
    int nSize;                              // 0x00
    int nCountSize;                         // 0x04
    long long nCountOffset;                 // 0x08
};
struct Property_1401AE120
{
    const char* szName;                     // 0x00
    int nKind;                              // 0x08
    unsigned long long nOffset;             // 0x10
    const void* pType;                      // 0x18
    PropertySize_1401AE120 tSize;           // 0x20
};

// The first property's name (and what is 0 before its type) is on a zero-filled page of the image, so it isn't known.
// 0x0000000140C84CE0
EnumType_0000000140122310* sub_0000000140C84CE0()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("ESOUND"))), { 4, -1, -1 } },
        { "startBindingKeySound", 5, 0x16C, (const void*)((long long)sub_00000001405F6130((const char*)("ESOUND"))), { 4, -1, -1 } },
        { "changeBindingSound", 5, 0x170, (const void*)((long long)sub_00000001405F6130((const char*)("ESOUND"))), { 4, -1, -1 } },
        { "cancelBindingSound", 5, 0x174, (const void*)((long long)sub_00000001405F6130((const char*)("ESOUND"))), { 4, -1, -1 } },
        { "clearBindingSound", 5, 0x178, (const void*)((long long)sub_00000001405F6130((const char*)("ESOUND"))), { 4, -1, -1 } },
        { "exitMenuKeySound", 5, 0x17C, (const void*)((long long)sub_00000001405F6130((const char*)("ESOUND"))), { 4, -1, -1 } },
        { "errorMessageSeconds", 2, 0x180, nullptr, { 4, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static KeyBindingPanel_0000000140C84CE0 s_tType("KeyBindingPanel", ((long long)sub_00000001405F6130((const char*)("Panel"))), s_aProperties);
    return &s_tType;
}
