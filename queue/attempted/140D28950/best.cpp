// The LobbyBackgroundPanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
long long sub_0000000140665A70(const void* pName);   // 0x0000000140665A70
extern char g_000000014179D380[];   // 0x000000014179D380

struct LobbyBackgroundPanel_0000000140D28950 : EnumType_000000014014D5A0
{
    LobbyBackgroundPanel_0000000140D28950(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_000000014179D380;
    }
    ~LobbyBackgroundPanel_0000000140D28950()
    {
        pVtbl = g_000000014179D380;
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
// 0x0000000140D28950
EnumType_000000014014D5A0* sub_0000000140D28950()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, RuntimeKind(0, "lobbyTabs"), 0x228, nullptr, { 4, -1, -1 } },
        { "lobbyTabs", 3, 0x168, nullptr, { 0x28, 3, -1 } },
        { "leftRect", 4, 0x22C, (const void*)sub_0000000140665A70("IntRect"), { 0x10, -1, -1 } },
        { "leftRectNarrow", 4, 0x23C, (const void*)sub_0000000140665A70("IntRect"), { 0x10, -1, -1 } },
        { "rightRect", 4, 0x24C, (const void*)sub_0000000140665A70("IntRect"), { 0x10, -1, -1 } },
        { "rightRectNarrow", 4, 0x25C, (const void*)sub_0000000140665A70("IntRect"), { 0x10, -1, -1 } },
        { "rightSubpanelRect", 4, 0x26C, (const void*)sub_0000000140665A70("IntRect"), { 0x10, -1, -1 } },
        { "rightSubpanelRectNarrow", 4, 0x27C, (const void*)sub_0000000140665A70("IntRect"), { 0x10, -1, -1 } },
        { "tutorialRects", 4, 0x28C, (const void*)sub_0000000140665A70("IntPoint"), { 8, 8, 0x30C } },
        { "tutorialNarrowRects", 4, 0x2CC, (const void*)sub_0000000140665A70("IntPoint"), { 8, 8, 0x310 } },
        { "playerClassScale", 4, 0x1E0, (const void*)sub_0000000140665A70("PlayerClassScale"), { 8, 8, 0x220 } },
        { "hardcoreCharacterNameColor", 4, 0x314, (const void*)sub_0000000140665A70("D2WinFontColor"), { 0x10, -1, -1 } },
        { "deadCharacterTransparency", 2, 0x334, nullptr, { 4, -1, -1 } },
        { "deadCharacterTint", 4, 0x338, (const void*)sub_0000000140665A70("Color"), { 0x10, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static LobbyBackgroundPanel_0000000140D28950 s_tType("LobbyBackgroundPanel", sub_0000000140665A70("Panel"), s_aProperties);
    return &s_tType;
}
