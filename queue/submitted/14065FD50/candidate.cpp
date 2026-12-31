// 0x000000014065FD50  width of a text with the current font style, at the UI's text scale, limited to nMax
// characters (mode nMode); the legacy measure when new text is off
#include <climits>
struct sub_0000000140154A50_Node
{
    char unk0x00[0x30];
    sub_0000000140154A50_Node* pParent;    // +0x30
    char unk0x38[0x48];
    float fScale;                          // +0x80
};
// 0x0000000140154A50
static __declspec(noinline) float sub_0000000140154A50(sub_0000000140154A50_Node* pNode)
{
    return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale;
}
struct UI
{
    char prefix[0x30];
    sub_0000000140154A50_Node* pParent;  // 0x30
    char pad38[0x80 - 0x38];
    float fScale;                       // 0x80
    char pad84[0xB9 - 0x84];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern float g_0000000141DEF328; // 0x0000000141DEF328
struct FontStyle;
extern FontStyle g_0000000141999DD0; // 0x0000000141999DD0
struct Offset { unsigned x, y; };
extern Offset g_0000000141999E08; // 0x0000000141999E08
// iblis: differs the two dwords at 0x141999E08 and 0x141999E0C read as one pair, cleared together
extern unsigned g_0000000141999E10; // 0x0000000141999E10
extern unsigned g_0000000141999E18; // 0x0000000141999E18
struct Point { int x, y; };
struct Font_140664260;
struct Glyph_140664260;
struct Style_140664260;
// noalias is non-original: the link saw that the callee keeps no pointer to the limits.
__declspec(noalias) void sub_0000000140664260(Font_140664260* pFont, Glyph_140664260* pGlyph, int* pResult, float fScale, const Style_140664260* pStyle); // 0x0000000140664260
unsigned long long sub_0000000140667790(const char*, unsigned long long, int); // 0x0000000140667790
inline bool Enabled() { auto ui = g_0000000141E076A8; if (ui) return ui->bEnabled; return g_0000000141DEF328 > 0.f; }
inline float TextScale()
{
    UI* ui = g_0000000141E076A8;
    if (ui)
        return (ui->pParent ? sub_0000000140154A50(ui->pParent) : 1.0f) * ui->fScale;
    return 1.0f;
}

// 0x000000014065FD50
unsigned long long sub_000000014065FD50(const char* text, unsigned long long nMax, int nMode, Point tLimits)
{
    if (Enabled())
    {
        const Offset tNone = {0, 0};
        unsigned nSaved = g_0000000141999E10;
        g_0000000141999E08 = tNone;
        g_0000000141999E18 = nMode;
        g_0000000141999E10 = (unsigned)nMax;
        tLimits.x = INT_MAX;
        tLimits.y = INT_MAX;
        Point result;
        sub_0000000140664260((Font_140664260*)text, (Glyph_140664260*)&g_0000000141999DD0, &result.x, TextScale(), (const Style_140664260*)&tLimits);
        g_0000000141999E10 = nSaved;
        return static_cast<unsigned>(result.x);
    }
    return sub_0000000140667790(text, nMax, nMode);
}
