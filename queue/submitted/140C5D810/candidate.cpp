struct UI
{
    char pad00[0xB9];
    bool bEnabled;                            // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern int g_0000000141DD23B8;   // 0x0000000141DD23B8
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000
bool sub_0000000140C5D990(int nKind);   // 0x0000000140C5D990
struct Hints_140C5D810
{
    char pad000[0xA88];
    int aKinds[3];                          // 0xA88
    int nKinds;                             // 0xA94
    bool bInGame;                           // 0xA98
};
inline bool IsScaled() { return g_0000000141DEF328 > 0.0f; }
inline bool UsesMouse_140C5D810() { UI* pUI = g_0000000141E076A8; return pUI ? pUI->bEnabled : IsScaled(); }
// One bit for each of the hints that can show now.
// 0x0000000140C5D810
unsigned int sub_0000000140C5D810(Hints_140C5D810* pHints)
{
    if (pHints->bInGame && (g_0000000141DD23B8 == 3 || g_0000000141DDF000[9] || g_0000000141DDF000[0x1B]))
        return 0;
    unsigned int nMask = 0;
    int i = 0; for (const int* p = pHints->aKinds; i < pHints->nKinds; ++i, ++p)
    {
        const int nKind = pHints->aKinds[i];
        if (!sub_0000000140C5D990(nKind))
            continue;
        if (!pHints->bInGame) { nMask |= (1 << i); continue; }
        {
            switch (nKind)
            {
            case 0:
                if (g_0000000141DDF000[4] || g_0000000141DDF000[0xB] || (g_0000000141DDF000[0x15] && g_0000000141DDF000[1])) continue;
                break;
            case 1:
                if (g_0000000141DDF000[2] || (g_0000000141DDF000[0x15] && (g_0000000141DDF000[1] || g_0000000141DDF000[4]))) continue; if (g_0000000141DDF000[0xB]) continue;
                break;
            case 2:
                if (g_0000000141DDF000[0xE])
                    continue;
                break;
            default:
                continue;
            }
            if (!UsesMouse_140C5D810()) nMask |= (1 << i); else if (!(g_0000000141DDF000[3] || g_0000000141DDF000[5])) nMask |= (1 << i);
        }
    }
    return nMask;
}
