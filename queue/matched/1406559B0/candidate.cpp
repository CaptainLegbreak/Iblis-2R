// The DropdownListWidget UI type: built on first use from its name, its base type and its table of properties.
struct WidgetType
{
    WidgetType(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~WidgetType();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_0000000141659C60[];   // 0x0000000141659C60

struct DropdownListWidget_00000001406559B0 : WidgetType
{
    DropdownListWidget_00000001406559B0(const char* szName, long long nBase, const void* pProperties) : WidgetType(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141659C60;
    }
    ~DropdownListWidget_00000001406559B0()
    {
        pVtbl = g_0000000141659C60;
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
// 0x00000001406559B0
WidgetType* sub_00000001406559B0()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, RuntimeKind(3, "background"), 0xE80, nullptr, { 0x28, 0xFA, 0x3594 } },
        { "background", 4, 0xA88, (const void*)((long long)sub_00000001405F6130((const char*)("GrowableImageWidget"))), { 0x3D8, -1, -1 } },
        { "onUpdateMessage", 6, 0xE60, nullptr, { 0x20, -1, -1 } },
        { "expandUpwards", 1, 0x3590, nullptr, { 1, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static DropdownListWidget_00000001406559B0 s_tType("DropdownListWidget", ((long long)sub_00000001405F6130((const char*)("ButtonWidget"))), s_aProperties);
    return &s_tType;
}
