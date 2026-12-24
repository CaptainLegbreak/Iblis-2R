// The SkillSelectButtonWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_0000000141633878[];   // 0x0000000141633878

struct SkillSelectButtonWidget_0000000140186C90 : EnumType_0000000140122310
{
    SkillSelectButtonWidget_0000000140186C90(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141633878;
    }
    ~SkillSelectButtonWidget_0000000140186C90()
    {
        pVtbl = g_0000000141633878;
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

// The first property's name (and what is 0 before its type) is on a zero-filled page of the image, so it isn't known.
// 0x0000000140186C90
EnumType_0000000140122310* sub_0000000140186C90()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("SkillSelectButtonSide"))), { 4, -1, -1 } },
        { "skillButton", 5, 0xB18, (const void*)((long long)sub_00000001405F6130((const char*)("SKILL_BUTTON"))), { 4, -1, -1 } },
        { "normalTint", 4, 0xA8C, (const void*)((long long)sub_00000001405F6130((const char*)("Color"))), { 0x10, -1, -1 } },
        { "auraTint", 4, 0xA9C, (const void*)((long long)sub_00000001405F6130((const char*)("Color"))), { 0x10, -1, -1 } },
        { "notEnoughManaTint", 4, 0xAAC, (const void*)((long long)sub_00000001405F6130((const char*)("Color"))), { 0x10, -1, -1 } },
        { "cooldownTint", 4, 0xABC, (const void*)((long long)sub_00000001405F6130((const char*)("Color"))), { 0x10, -1, -1 } },
        { "inTownTint", 4, 0xACC, (const void*)((long long)sub_00000001405F6130((const char*)("Color"))), { 0x10, -1, -1 } },
        { "invalidTint", 4, 0xADC, (const void*)((long long)sub_00000001405F6130((const char*)("Color"))), { 0x10, -1, -1 } },
        { "skillIconFilenames", 3, 0xB20, nullptr, { 0x28, 9, 0xC88 } },
        { "tooltipPadding", 0, 0xC8C, nullptr, { 4, -1, -1 } },
        { "alwaysGetAlt", 1, 0xC90, nullptr, { 1, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static SkillSelectButtonWidget_0000000140186C90 s_tType("SkillSelectButtonWidget", ((long long)sub_00000001405F6130((const char*)("ButtonWidget"))), s_aProperties);
    return &s_tType;
}
