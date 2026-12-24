extern int g_0000000141DD231C;    // 0x0000000141DD231C
extern int g_0000000141DD2398;    // 0x0000000141DD2398
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern char g_0000000141DCF2EF;   // 0x0000000141DCF2EF
extern int g_0000000141DD2374;    // 0x0000000141DD2374

struct Flags_14006EDA0
{
    bool bFirst;    // 0x00
    bool bSecond;   // 0x01
};

// Builds a pair of flags from global settings.
// 0x000000014006EDA0
Flags_14006EDA0 sub_000000014006EDA0()
{
    Flags_14006EDA0 tFlags = {};
    if (g_0000000141DD231C)
        tFlags.bSecond = true;
    if (g_0000000141DD2398 && (g_0000000141DCF25F || !g_0000000141DCF2EF))
        tFlags.bSecond = true;
    if (g_0000000141DD2374)
        tFlags.bFirst = true;
    return tFlags;
}
