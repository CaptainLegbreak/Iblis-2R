// The DropdownListWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_0000000141746838[];   // 0x0000000141746838

struct DropdownListWidget_00000001406C5290 : EnumType_000000014014D5A0
{
    DropdownListWidget_00000001406C5290(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141746838;
    }
    ~DropdownListWidget_00000001406C5290()
    {
        pVtbl = g_0000000141746838;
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
// 0x00000001406C5290
EnumType_000000014014D5A0* sub_00000001406C5290()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, RuntimeKind(3, "background"), 0xE80, nullptr, { 0x28, 0xFA, 0x3594 } },
        { "background", 4, 0xA88, (const void*)((long long)sub_0000000140665A70((const char*)("GrowableImageWidget"))), { 0x3D8, -1, -1 } },
        { "onUpdateMessage", 6, 0xE60, nullptr, { 0x20, -1, -1 } },
        { "expandUpwards", 1, 0x3590, nullptr, { 1, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static DropdownListWidget_00000001406C5290 s_tType("DropdownListWidget", ((long long)sub_0000000140665A70((const char*)("ButtonWidget"))), s_aProperties);
    return &s_tType;
}
