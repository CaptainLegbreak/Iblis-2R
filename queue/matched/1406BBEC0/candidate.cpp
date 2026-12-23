// The NineTileImageWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_0000000141745740[];   // 0x0000000141745740

struct NineTileImageWidget_00000001406BBEC0 : EnumType_000000014014D5A0
{
    NineTileImageWidget_00000001406BBEC0(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141745740;
    }
    ~NineTileImageWidget_00000001406BBEC0()
    {
        pVtbl = g_0000000141745740;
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
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// A property's kind (int 0, bool 1, float 2, string 3). In the original this is a per-type function of another file that
// the link inlined, after the compiler had moved the constant part of the table to static data: everything from here on
// is stored at run time. non-original: the test on the next name's address stands for that call and leaves no code.
__forceinline int RuntimeKind(int nKind, const char* szNext)
{
    if ((unsigned long long)szNext & 3)
        _ReadWriteBarrier();
    return nKind;
}

// The first property's name (and what is 0 before its type) is on a zero-filled page of the image, so it isn't known.
// 0x00000001406BBEC0
EnumType_000000014014D5A0* sub_00000001406BBEC0()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, RuntimeKind(2, "allowScissorResizing"), 0x140, nullptr, { 4, -1, -1 } },
        { "allowScissorResizing", 1, 0x144, nullptr, { 1, -1, -1 } },
        { "padding", 4, 0x148, (const void*)((long long)sub_0000000140665A70((const char*)("IntRectMargin"))), { 0x10, -1, -1 } },
        { "backgroundColor", 4, 0x158, (const void*)((long long)sub_0000000140665A70((const char*)("Color"))), { 0x10, -1, -1 } },
        { "tileFrames", 4, 0x168, (const void*)((long long)sub_0000000140665A70((const char*)("NineTileFrames"))), { 0x144, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static NineTileImageWidget_00000001406BBEC0 s_tType("NineTileImageWidget", ((long long)sub_0000000140665A70((const char*)("ImageWidget"))), s_aProperties);
    return &s_tType;
}
