// The SpriteColoringHelper UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_0000000141649DA0[];   // 0x0000000141649DA0

struct SpriteColoringHelper_000000014048A8A0 : EnumType_0000000140122310
{
    SpriteColoringHelper_000000014048A8A0(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141649DA0;
    }
    ~SpriteColoringHelper_000000014048A8A0()
    {
        pVtbl = g_0000000141649DA0;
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
// 0x000000014048A8A0
EnumType_0000000140122310* sub_000000014048A8A0()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("SpriteColorRange"))), { 0x18, 9, -1 } },
        { "colorTransform", 4, 0x160, (const void*)((long long)sub_00000001405F6130((const char*)("SpriteColorTransform"))), { 0x48, 0x15, -1 } },
        { "colorRangeOverride", 4, 0x748, (const void*)((long long)sub_00000001405F6130((const char*)("SpriteColorRangeOverride"))), { 0x40, 0x50, 0x1B48 } },
        { "colorTransformOverride", 4, 0x1B50, (const void*)((long long)sub_00000001405F6130((const char*)("SpriteColorTransformOverride"))), { 0x78, 0x14, 0x24B0 } },
        { "alwaysRefreshOverrides", 1, 0x24B4, nullptr, { 1, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static SpriteColoringHelper_000000014048A8A0 s_tType("SpriteColoringHelper", ((long long)sub_00000001405F6130((const char*)("Widget"))), s_aProperties);
    return &s_tType;
}
