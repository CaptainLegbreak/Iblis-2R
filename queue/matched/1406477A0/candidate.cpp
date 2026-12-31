
struct UI
{
    char unk0x00[0xD8];
    bool bD8;                               // 0xD8: before a game is entered
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Widget
{
    char unk0x00[0x51];
    bool visible;                               // 0x51: shown
};
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
void sub_0000000140130EC0(unsigned int nValue, bool bFlag);   // 0x0000000140130EC0
struct Screen_1406060E0;
void sub_00000001406060E0(Screen_1406060E0* pPanel);   // 0x00000001406060E0

struct ChatTarget_1406477A0
{
    int nType = 17;                         // 0x00
    int n04 = 0;                            // 0x04
    void* p08 = nullptr;                    // 0x08
    char szFirst[0x70] = "";                // 0x10
    unsigned long long n80 = 0;             // 0x80
    unsigned long long n88 = 0;             // 0x88
    char szThird[0x3D] = "";           // 0x90
    int nD0 = 0;                            // 0xD0
    int aD4[13] = {};                       // 0xD4
};
extern ChatTarget_1406477A0 g_00000001418B2E10;   // 0x00000001418B2E10
// iblis: differs the other unit only takes its bytes; this is the struct written here

static __forceinline Widget* GetPanel_1406477A0(const char* szName)
{
    return g_0000000141E076A8 ? sub_0000000140620140(g_0000000141E076A8, szName) : nullptr;
}
static __forceinline bool IsInFrontEnd_1406477A0() { return !g_0000000141E076A8 || g_0000000141E076A8->bD8; }

// Clears who the chat goes to when the chat panel closes.
// 0x00000001406477A0
void sub_00000001406477A0(Screen_1406060E0* pPanel)
{
    Widget* pChat = GetPanel_1406477A0("ChatPanel");
    const bool bChat = pChat && pChat->visible;
    if (!IsInFrontEnd_1406477A0() && !bChat)
        sub_0000000140130EC0(1, true);
    ChatTarget_1406477A0 tNone;
    g_00000001418B2E10 = tNone;
    sub_00000001406060E0(pPanel);
}
