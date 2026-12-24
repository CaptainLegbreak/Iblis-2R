// The AttributeBallWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_00000001416AC520[];   // 0x00000001416AC520

struct AttributeBallWidget_0000000140C77700 : EnumType_0000000140122310
{
    AttributeBallWidget_0000000140C77700(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_00000001416AC520;
    }
    ~AttributeBallWidget_0000000140C77700()
    {
        pVtbl = g_00000001416AC520;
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
// 0x0000000140C77700
EnumType_0000000140122310* sub_0000000140C77700()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("AttributeBallType"))), { 4, -1, -1 } },
        { "minLiquidHeight", 0, 0x55C, nullptr, { 4, -1, -1 } },
        { "potionPreviewTransparency", 2, 0x560, nullptr, { 4, -1, -1 } },
        { "maxSmoothingSeconds", 2, 0x564, nullptr, { 4, -1, -1 } },
        { "jumpSmoothingSeconds", 2, 0x568, nullptr, { 4, -1, -1 } },
        { "smoothDecrease", 1, 0x56C, nullptr, { 1, -1, -1 } },
        { "filename", 3, 0x598, nullptr, { 0x28, -1, -1 } },
        { "textDisplayName", 3, 0x570, nullptr, { 0x28, -1, -1 } },
        { "poisonHsvTransform", 4, 0x620, (const void*)((long long)sub_00000001405F6130((const char*)("bcVec4"))), { 0x10, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static AttributeBallWidget_0000000140C77700 s_tType("AttributeBallWidget", ((long long)sub_00000001405F6130((const char*)("FocusableWidget"))), s_aProperties);
    return &s_tType;
}
