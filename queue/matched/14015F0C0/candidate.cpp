// Tells whether the state allows it: one of two flags set, a blocking flag clear and the global lock clear; the
// alternate mode only checks the second flag and the blocking flag.
bool sub_00000001400BD230(bool bFlag);   // 0x00000001400BD230
extern bool g_0000000141E28F1A;   // 0x0000000141E28F1A
// iblis: differs read as a volatile (or atomic) flag: the original loads it with movzx and tests the register
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern bool g_0000000141EDADCC;   // 0x0000000141EDADCC
extern unsigned char g_0000000141EDADCD;   // 0x0000000141EDADCD
extern bool g_0000000141EDADCF;   // 0x0000000141EDADCF

inline bool IsAllowed_14015F0C0()
{
    return (g_0000000141EDADCC || g_0000000141EDADCD) && !g_0000000141EDADCF && !(*(volatile bool*)&g_0000000141E28F1A);
}

inline int IsAllowedAlt_14015F0C0()
{
    if (g_0000000141EBE4B7)
        return g_0000000141EDADCD && !g_0000000141EDADCF;
    return IsAllowed_14015F0C0();
}

// 0x000000014015F0C0
bool sub_000000014015F0C0()
{
    if (sub_00000001400BD230(false))
        return IsAllowed_14015F0C0();
    return IsAllowedAlt_14015F0C0() != 0;
}
