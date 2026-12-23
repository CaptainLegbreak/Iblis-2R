// The SkillSelectPanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_0000000141795B20[];   // 0x0000000141795B20

struct SkillSelectPanel_0000000140CC00B0 : EnumType_000000014014D5A0
{
    SkillSelectPanel_0000000140CC00B0(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141795B20;
    }
    ~SkillSelectPanel_0000000140CC00B0()
    {
        pVtbl = g_0000000141795B20;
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
// 0x0000000140CC00B0
EnumType_000000014014D5A0* sub_0000000140CC00B0()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_0000000140665A70((const char*)("SkillSelectDisplayGroup"))), { 0x190, 7, 0xC58 } },
        { "centerMirrorSkills", 1, 0xC5C, nullptr, { 1, -1, -1 } },
        { "centerMirrorGapWidth", 0, 0xC60, nullptr, { 4, -1, -1 } },
        { "leftAlignSkills", 1, 0xC64, nullptr, { 1, -1, -1 } },
        { "titlePadding", 4, 0xC68, (const void*)((long long)sub_0000000140665A70((const char*)("IntRectMargin"))), { 0x10, -1, -1 } },
        { "skillPadding", 4, 0xC78, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "forceTrayMargin", 0, 0xC80, nullptr, { 4, -1, -1 } },
        { "wrapFocusHorizontal", 1, 0xCC0, nullptr, { 1, -1, -1 } },
        { "wrapFocusVertical", 1, 0xCC1, nullptr, { 1, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static SkillSelectPanel_0000000140CC00B0 s_tType("SkillSelectPanel", ((long long)sub_0000000140665A70((const char*)("Panel"))), s_aProperties);
    return &s_tType;
}
