// The GameCreatorPanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
long long sub_0000000140665A70(const void* pName);   // 0x0000000140665A70
extern char g_0000000141737B38[];   // 0x0000000141737B38

struct GameCreatorPanel_00000001404E9CF0 : EnumType_000000014014D5A0
{
    GameCreatorPanel_00000001404E9CF0(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141737B38;
    }
    ~GameCreatorPanel_00000001404E9CF0()
    {
        pVtbl = g_0000000141737B38;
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
// 0x00000001404E9CF0
EnumType_000000014014D5A0* sub_00000001404E9CF0()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, RuntimeKind(3, "disabledActFontColor"), 0x168, nullptr, { 0x28, 9, -1 } },
        { "disabledActFontColor", 4, 0x394, (const void*)sub_0000000140665A70("D2WinFontColor"), { 0x10, -1, -1 } },
        { "selectedActFontColor", 4, 0x3A4, (const void*)sub_0000000140665A70("D2WinFontColor"), { 0x10, -1, -1 } },
        { "unselectedActFontColor", 4, 0x3B4, (const void*)sub_0000000140665A70("D2WinFontColor"), { 0x10, -1, -1 } },
        { "questButtonFocusIndicatorFilename", 3, 0x2D8, nullptr, { 0x28, -1, -1 } },
        { "questButtonFocusIndicatorOffset", 4, 0x300, (const void*)sub_0000000140665A70("IntPoint"), { 8, -1, -1 } },
        { "option1Legend", 3, 0x308, nullptr, { 0x28, -1, -1 } },
        { "option2Legend", 3, 0x330, nullptr, { 0x28, -1, -1 } },
        { "isGameNameFilter", 1, 0x358, nullptr, { 1, -1, -1 } },
        { "shiftStatusIconPosition1", 4, 0x460, (const void*)sub_0000000140665A70("IntPoint"), { 8, -1, -1 } },
        { "shiftStatusIconPosition2", 4, 0x468, (const void*)sub_0000000140665A70("IntPoint"), { 8, -1, -1 } },
        { "sound", 3, 0x360, nullptr, { 0x28, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static GameCreatorPanel_00000001404E9CF0 s_tType("GameCreatorPanel", sub_0000000140665A70("Panel"), s_aProperties);
    return &s_tType;
}
