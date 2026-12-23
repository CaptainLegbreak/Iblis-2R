// The GameListPanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_0000000141736E50[];   // 0x0000000141736E50

struct GameListPanel_00000001404DA200 : EnumType_000000014014D5A0
{
    GameListPanel_00000001404DA200(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141736E50;
    }
    ~GameListPanel_00000001404DA200()
    {
        pVtbl = g_0000000141736E50;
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
// 0x00000001404DA200
EnumType_000000014014D5A0* sub_00000001404DA200()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, RuntimeKind(3, "defaultFilterTextColor"), 0x198, nullptr, { 0x28, 3, -1 } },
        { "defaultFilterTextColor", 4, 0x10D8, (const void*)((long long)sub_0000000140665A70((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { "noneFilterTextColor", 4, 0x10E8, (const void*)((long long)sub_0000000140665A70((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { "shiftStatusIconPosition1", 4, 0x1098, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "shiftStatusIconPosition2", 4, 0x10A0, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "pingBucket", 0, 0x1000, nullptr, { 4, 5, 0x1014 } },
        { "sound", 3, 0x1018, nullptr, { 0x28, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static GameListPanel_00000001404DA200 s_tType("GameListPanel", ((long long)sub_0000000140665A70((const char*)("Panel"))), s_aProperties);
    return &s_tType;
}
