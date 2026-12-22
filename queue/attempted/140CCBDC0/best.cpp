// The SkillsTreePanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
long long sub_0000000140665A70(const void* pName);   // 0x0000000140665A70
extern char g_0000000141797080[];   // 0x0000000141797080

struct SkillsTreePanel_0000000140CCBDC0 : EnumType_000000014014D5A0
{
    SkillsTreePanel_0000000140CCBDC0(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141797080;
    }
    ~SkillsTreePanel_0000000140CCBDC0()
    {
        pVtbl = g_0000000141797080;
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
// 0x0000000140CCBDC0
EnumType_000000014014D5A0* sub_0000000140CCBDC0()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, RuntimeKind(0, "skillColumn"), 0x168, nullptr, { 4, 6, -1 } },
        { "skillColumn", 0, 0x180, nullptr, { 4, 3, -1 } },
        { "skillButtonFile", 3, 0x190, nullptr, { 0x28, 8, -1 } },
        { "skillBackgroundFile", 3, 0x2D0, nullptr, { 0x28, 8, -1 } },
        { "textTab0", 3, 0x410, nullptr, { 0x28, 8, -1 } },
        { "textTab1", 3, 0x550, nullptr, { 0x28, 8, -1 } },
        { "textTab2", 3, 0x690, nullptr, { 0x28, 8, -1 } },
        { "lockedColor", 4, 0x7D0, (const void*)sub_0000000140665A70("D2WinFontColor"), { 0x10, -1, -1 } },
        { "grantedColor", 4, 0x7E0, (const void*)sub_0000000140665A70("D2WinFontColor"), { 0x10, -1, -1 } },
        { "disabledButtonTint", 4, 0x7F0, (const void*)sub_0000000140665A70("Color"), { 0x10, -1, -1 } },
        { "hoverButtonTint", 4, 0x800, (const void*)sub_0000000140665A70("Color"), { 0x10, -1, -1 } },
        { "grantedButtonTint", 4, 0x810, (const void*)sub_0000000140665A70("Color"), { 0x10, -1, -1 } },
        { "activeTabFontColor", 4, 0x820, (const void*)sub_0000000140665A70("D2WinFontColor"), { 0x10, -1, -1 } },
        { "inactiveTabFontColor", 4, 0x830, (const void*)sub_0000000140665A70("D2WinFontColor"), { 0x10, -1, -1 } },
        { "cancelPositionX", 0, 0x860, nullptr, { 4, 3, -1 } },
        { "cancelPositionCode", 0, 0x86C, nullptr, { 4, 8, -1 } },
        { "skillButtonPadding", 4, 0x88C, (const void*)sub_0000000140665A70("IntPoint"), { 8, -1, -1 } },
        { "focusIndicatorFilename", 3, 0x898, nullptr, { 0x28, -1, -1 } },
        { "focusIndicatorOffset", 4, 0x8C0, (const void*)sub_0000000140665A70("IntPoint"), { 8, -1, -1 } },
        { "focusIndicatorPadding", 4, 0x8C8, (const void*)sub_0000000140665A70("IntRectMargin"), { 0x10, -1, -1 } },
        { "skillChoicesRemainingActiveFontColor", 4, 0x840, (const void*)sub_0000000140665A70("D2WinFontColor"), { 0x10, -1, -1 } },
        { "skillChoicesRemainingInactiveFontColor", 4, 0x850, (const void*)sub_0000000140665A70("D2WinFontColor"), { 0x10, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static SkillsTreePanel_0000000140CCBDC0 s_tType("SkillsTreePanel", sub_0000000140665A70("Panel"), s_aProperties);
    return &s_tType;
}
