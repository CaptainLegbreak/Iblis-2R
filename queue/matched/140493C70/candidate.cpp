// The PlayerLoaderWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_000000014164A520[];   // 0x000000014164A520

struct PlayerLoaderWidget_0000000140493C70 : EnumType_0000000140122310
{
    PlayerLoaderWidget_0000000140493C70(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_000000014164A520;
    }
    ~PlayerLoaderWidget_0000000140493C70()
    {
        pVtbl = g_000000014164A520;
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
// 0x0000000140493C70
EnumType_0000000140122310* sub_0000000140493C70()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("PLAYER_CLASS"))), { 4, -1, -1 } },
        { "position", 4, 0xD40, (const void*)((long long)sub_00000001405F6130((const char*)("bcVec3"))), { 0xC, -1, -1 } },
        { "yawDegrees", 2, 0xD4C, nullptr, { 4, -1, -1 } },
        { "scale", 2, 0xD50, nullptr, { 4, -1, -1 } },
        { "animation", 3, 0xD58, nullptr, { 0x28, -1, -1 } },
        { "animationSpeed", 2, 0xD80, nullptr, { 4, -1, -1 } },
        { "leftHand", 3, 0xD88, nullptr, { 0x28, -1, -1 } },
        { "rightHand", 3, 0xDB0, nullptr, { 0x28, -1, -1 } },
        { "head", 3, 0xDD8, nullptr, { 0x28, -1, -1 } },
        { "shield", 3, 0xE00, nullptr, { 0x28, -1, -1 } },
        { "torso", 5, 0xE28, (const void*)((long long)sub_00000001405F6130((const char*)("PlayerComponentVariant"))), { 4, -1, -1 } },
        { "legs", 5, 0xE2C, (const void*)((long long)sub_00000001405F6130((const char*)("PlayerComponentVariant"))), { 4, -1, -1 } },
        { "rightArm", 5, 0xE30, (const void*)((long long)sub_00000001405F6130((const char*)("PlayerComponentVariant"))), { 4, -1, -1 } },
        { "leftArm", 5, 0xE34, (const void*)((long long)sub_00000001405F6130((const char*)("PlayerComponentVariant"))), { 4, -1, -1 } },
        { "spec1", 5, 0xE38, (const void*)((long long)sub_00000001405F6130((const char*)("PlayerComponentVariant"))), { 4, -1, -1 } },
        { "spec2", 5, 0xE3C, (const void*)((long long)sub_00000001405F6130((const char*)("PlayerComponentVariant"))), { 4, -1, -1 } },
        { "captureInView", 0, 0xE44, nullptr, { 4, -1, -1 } },
        { "moveAlways", 1, 0xE4C, nullptr, { 1, -1, -1 } },
        { "triggerReload", 1, 0xE40, nullptr, { 1, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static PlayerLoaderWidget_0000000140493C70 s_tType("PlayerLoaderWidget", ((long long)sub_00000001405F6130((const char*)("Widget"))), s_aProperties);
    return &s_tType;
}
