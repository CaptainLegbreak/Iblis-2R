// The GrowableImageWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_0000000141744D08[];   // 0x0000000141744D08

struct GrowableImageWidget_00000001406B4FE0 : EnumType_000000014014D5A0
{
    GrowableImageWidget_00000001406B4FE0(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141744D08;
    }
    ~GrowableImageWidget_00000001406B4FE0()
    {
        pVtbl = g_0000000141744D08;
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
// 0x00000001406B4FE0
EnumType_000000014014D5A0* sub_00000001406B4FE0()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_0000000140665A70((const char*)("ImageWidget"))), { 0x140, -1, -1 } },
        { "rightCap", 4, 0x280, (const void*)((long long)sub_0000000140665A70((const char*)("ImageWidget"))), { 0x140, -1, -1 } },
        { "leftCapOffset", 4, 0x3C0, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "rightCapOffset", 4, 0x3C8, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "placeCapsOutsideRect", 1, 0x3D0, nullptr, { 1, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static GrowableImageWidget_00000001406B4FE0 s_tType("GrowableImageWidget", ((long long)sub_0000000140665A70((const char*)("ImageWidget"))), s_aProperties);
    return &s_tType;
}
