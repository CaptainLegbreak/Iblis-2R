// The AttributeBallWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_0000000141799C60[];   // 0x0000000141799C60

struct AttributeBallWidget_0000000140CFA520 : EnumType_000000014014D5A0
{
    AttributeBallWidget_0000000140CFA520(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141799C60;
    }
    ~AttributeBallWidget_0000000140CFA520()
    {
        pVtbl = g_0000000141799C60;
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
// 0x0000000140CFA520
EnumType_000000014014D5A0* sub_0000000140CFA520()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_0000000140665A70((const char*)("AttributeBallType"))), { 4, -1, -1 } },
        { "minLiquidHeight", 0, 0x55C, nullptr, { 4, -1, -1 } },
        { "potionPreviewTransparency", 2, 0x560, nullptr, { 4, -1, -1 } },
        { "maxSmoothingSeconds", 2, 0x564, nullptr, { 4, -1, -1 } },
        { "jumpSmoothingSeconds", 2, 0x568, nullptr, { 4, -1, -1 } },
        { "smoothDecrease", 1, 0x56C, nullptr, { 1, -1, -1 } },
        { "filename", 3, 0x598, nullptr, { 0x28, -1, -1 } },
        { "textDisplayName", 3, 0x570, nullptr, { 0x28, -1, -1 } },
        { "poisonHsvTransform", 4, 0x620, (const void*)((long long)sub_0000000140665A70((const char*)("bcVec4"))), { 0x10, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static AttributeBallWidget_0000000140CFA520 s_tType("AttributeBallWidget", ((long long)sub_0000000140665A70((const char*)("FocusableWidget"))), s_aProperties);
    return &s_tType;
}
