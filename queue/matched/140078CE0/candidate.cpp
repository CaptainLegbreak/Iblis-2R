extern int g_0000000141EC15F4;    // 0x0000000141EC15F4
extern int g_0000000141EC1670;    // 0x0000000141EC1670
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern char g_0000000141EBE5C7;   // 0x0000000141EBE5C7
extern int g_0000000141EC164C;    // 0x0000000141EC164C

struct Flags_140078CE0
{
    bool bFirst;    // 0x00
    bool bSecond;   // 0x01
};

// Builds a pair of flags from global settings.
// 0x0000000140078CE0
Flags_140078CE0 sub_0000000140078CE0()
{
    Flags_140078CE0 tFlags = {};
    if (g_0000000141EC15F4)
        tFlags.bSecond = true;
    if (g_0000000141EC1670 && (g_0000000141EBE4B7 || !g_0000000141EBE5C7))
        tFlags.bSecond = true;
    if (g_0000000141EC164C)
        tFlags.bFirst = true;
    return tFlags;
}
