// The Widget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_000000014173E2D8[];   // 0x000000014173E2D8

struct Widget_0000000140666BF0 : EnumType_000000014014D5A0
{
    Widget_0000000140666BF0(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_000000014173E2D8;
    }
    ~Widget_0000000140666BF0()
    {
        pVtbl = g_000000014173E2D8;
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
// 0x0000000140666BF0
EnumType_000000014014D5A0* sub_0000000140666BF0()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_0000000140665A70((const char*)("ScaledIntRect"))), { 0x14, -1, -1 } },
        { "hitMargin", 4, 0x38, (const void*)((long long)sub_0000000140665A70((const char*)("IntRectMargin"))), { 0x10, -1, -1 } },
        { "anchor", 4, 0x48, (const void*)((long long)sub_0000000140665A70((const char*)("FloatPoint"))), { 8, -1, -1 } },
        { "fitToParent", 1, 0x52, nullptr, { 1, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static Widget_0000000140666BF0 s_tType("Widget", ((long long)sub_0000000140665A70((const char*)(""))), s_aProperties);
    return &s_tType;
}
