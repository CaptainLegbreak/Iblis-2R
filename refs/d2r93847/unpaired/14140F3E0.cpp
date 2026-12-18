// Picks the string 0x1429D97A8 for a ".bgs.battle.net" host (0x141227B90 finds it), else 0x1429D97A0. Written from
// the disassembly.

extern const char* g_00000001429D97A0;   // 0x00000001429D97A0
extern const char* g_00000001429D97A8;   // 0x00000001429D97A8
const char* sub_0000000141227B90(const char* szString, const char* szFind);   // 0x0000000141227B90

// 0x000000014140F3E0
const char* sub_000000014140F3E0(const char* szHost)
{
    const char* szResult = g_00000001429D97A0;
    if (sub_0000000141227B90(szHost, ".bgs.battle.net"))
    {
        szResult = g_00000001429D97A8;
    }

    return szResult;
}
