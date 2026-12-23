// iblis: std:c++17
// The TutorialTooltipChildFormat type: built on first use from its name and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

struct TutorialTooltipChildFormat_00000001404E4190 : EnumType_000000014014D5A0
{
    TutorialTooltipChildFormat_00000001404E4190(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties) {}
    ~TutorialTooltipChildFormat_00000001404E4190() {}
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
// A property a layout file can set: where it is in the object and its type.
struct PropertySize_1404E4190
{
    int nSize;                              // 0x00
    int nCountSize;                         // 0x04
    long long nCountOffset;                 // 0x08
};
struct Property_1404E4190
{
    const char* szName;                     // 0x00
    int nKind;                              // 0x08
    unsigned long long nOffset;             // 0x10
    const void* pType;                      // 0x18
    PropertySize_1404E4190 tSize;           // 0x20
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

// The first property's name is on a zero-filled page of the image, so it isn't known.
// 0x00000001404E4190
void sub_00000001404E4190()
{
    static Property_1404E4190 s_aProperties[] = {
        { nullptr, RuntimeKind(3, "titleRect"), 0, nullptr, { 0x28, -1, -1 } },
        { "titleRect", 4, 0x28, sub_0000000140665A70("IntPoint"), { 0x8, -1, -1 } },
        { "titleText", 3, 0x30, nullptr, { 0x28, -1, -1 } },
        { "textRect", 4, 0x58, sub_0000000140665A70("IntRect"), { 0x10, -1, -1 } },
        { "text", 3, 0x68, nullptr, { 0x28, -1, -1 } },
        { "confirmRect", 4, 0x90, sub_0000000140665A70("IntPoint"), { 0x8, -1, -1 } },
        { "dismissRect", 4, 0x98, sub_0000000140665A70("IntPoint"), { 0x8, -1, -1 } },
        { "highlightRect", 4, 0xA0, sub_0000000140665A70("IntRect"), { 0x10, -1, -1 } },
        { "tooltipAnchor", 4, 0xB0, sub_0000000140665A70("FloatPoint"), { 0x8, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static TutorialTooltipChildFormat_00000001404E4190 s_tType("TutorialTooltipChildFormat", 0, s_aProperties);
}
