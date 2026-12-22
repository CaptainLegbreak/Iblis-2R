struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void* sub_000000014065E330();   // 0x000000014065E330
void sub_0000000140660080(void* pChat);   // 0x0000000140660080
void sub_00000001407B7840();   // 0x00000001407B7840
void sub_0000000140C81E80();   // 0x0000000140C81E80
void sub_0000000140C84010();   // 0x0000000140C84010
void sub_00000001400AC3A0(int nValue);   // 0x00000001400AC3A0

struct Widget
{
    char aUnknown00[0x51];
    bool visible;                           // 0x51
};
struct UI;
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
extern UI* g_0000000141EF6910; // 0x0000000141EF6910

struct Request_1404C5470
{
    int nKind;                              // 0x00
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10

    Request_1404C5470() {}
};
int sub_0000000140C22B60(void* pThis, int nValue, Request_1404C5470* pRequest);   // 0x0000000140C22B60

extern int volatile g_0000000141EF8FFC;   // 0x0000000141EF8FFC
extern bool g_0000000141D705D7;   // 0x0000000141D705D7
extern bool g_0000000141D70682;   // 0x0000000141D70682

inline Widget* FindPanel_1404C5470(const char* szName)
{
    return g_0000000141EF6910 ? sub_000000014068FC60(g_0000000141EF6910, szName) : nullptr;
}

// 0x00000001404C5470
void sub_00000001404C5470()
{
    if (g_0000000141EF8FFC != 2)
        sub_00000001407B7840();
    sub_0000000140C81E80();
    sub_0000000140660080(sub_000000014065E330());
    Widget* pMenu = FindPanel_1404C5470("MainMenuPanel");
    Widget* pLobby = FindPanel_1404C5470("LobbyBackgroundPanel");
    if ((pMenu && pMenu->visible) || (pLobby && pLobby->visible))
    {
        Request_1404C5470 tRequest;
        tRequest.nKind = 0;
        tRequest.n08 = 0;
        tRequest.n10 = 0;
        if (sub_0000000140C22B60((char*)sub_0000000140C062C0() + 0x545490, 0, &tRequest) != 2
            && g_0000000141D705D7 && g_0000000141D70682)
            sub_0000000140C84010();
    }
    sub_00000001400AC3A0(0);
}
