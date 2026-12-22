// The SpriteColorRangeOverride UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
long long sub_0000000140665A70(const void* pName);   // 0x0000000140665A70

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// A property's kind. In the original this is a per-type function that the link inlined, after the compiler had moved
// the constant part of the table to static data: everything from here on is stored at run time.
// non-original: the test on the next name's address stands for that call and leaves no code.
__forceinline int RuntimeKind(int nKind, const char* szNext)
{
    _ReadWriteBarrier();
    return nKind;
}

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

// 0x00000001404D6AD0
void sub_00000001404D6AD0()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, RuntimeKind(3, "range"), 0, nullptr, { 0x28, -1, -1 } },
        { "range", 4, 0x28, (const void*)sub_0000000140665A70("SpriteColorRange"), { 0x18, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static EnumType_000000014014D5A0 s_tType("SpriteColorRangeOverride", 0, s_aProperties);
}
