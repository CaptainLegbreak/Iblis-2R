// 0x00000001406CF8F0  width of a text with the current font style, at the UI's text scale, limited to nMax
// characters (mode nMode); the legacy measure when new text is off
#include <climits>
struct sub_0000000140189160_Node
{
    char unk0x00[0x30];
    sub_0000000140189160_Node* pParent;    // +0x30
    char unk0x38[0x48];
    float fScale;                          // +0x80
};
// 0x0000000140189160
static __declspec(noinline) float sub_0000000140189160(sub_0000000140189160_Node* pNode)
{
    return (pNode->pParent ? sub_0000000140189160(pNode->pParent) : 1.0f) * pNode->fScale;
}
struct UI
{
    char prefix[0x30];
    sub_0000000140189160_Node* pScaleNode;  // 0x30
    char pad38[0x80 - 0x38];
    float fTextScale;                       // 0x80
    char pad84[0xB9 - 0x84];
    bool textEnabled;                       // 0xB9
};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590
struct FontStyle;
extern FontStyle g_0000000141A88FD0; // 0x0000000141A88FD0
struct Offset { unsigned x, y; };
extern Offset g_0000000141A89008; // 0x0000000141A89008
// iblis: differs the two dwords at 0x141A89008 and 0x141A8900C read as one pair, cleared together
extern unsigned g_0000000141A89010; // 0x0000000141A89010
extern unsigned g_0000000141A89018; // 0x0000000141A89018
struct Point { int x, y; };
__declspec(noalias) void sub_00000001406D3E90(const char*, FontStyle*, Point*, float, const Point*); // 0x00000001406D3E90
__declspec(noalias) unsigned long long sub_00000001406D73C0(const char*, unsigned long long, int); // 0x00000001406D73C0
inline bool Enabled() { auto ui = g_0000000141EF6910; if (ui) return ui->textEnabled; return g_0000000141EDE590 > 0.f; }
inline float TextScale()
{
    UI* ui = g_0000000141EF6910;
    if (ui)
        return (ui->pScaleNode ? sub_0000000140189160(ui->pScaleNode) : 1.0f) * ui->fTextScale;
    return 1.0f;
}

// 0x00000001406CF8F0
unsigned long long sub_00000001406CF8F0(const char* text, unsigned long long nMax, int nMode, Point tLimits)
{
    if (!(!Enabled())) { 
    unsigned nSaved = g_0000000141A89010;
    g_0000000141A89008 = Offset{};
    g_0000000141A89018 = nMode;
    g_0000000141A89010 = (unsigned)nMax;
    tLimits.x = INT_MAX;
    tLimits.y = INT_MAX;
    Point result;
    sub_00000001406D3E90(text, &g_0000000141A88FD0, &result, TextScale(), &tLimits);
    g_0000000141A89010 = nSaved;
    return static_cast<unsigned>(result.x); } return sub_00000001406D73C0(text, nMax, nMode);
}
