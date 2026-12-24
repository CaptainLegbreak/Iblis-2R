struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void* sub_00000001405EE970();   // 0x00000001405EE970
void sub_00000001405F06C0(void* pChat);   // 0x00000001405F06C0
void sub_0000000140747B30();   // 0x0000000140747B30
void sub_0000000140C06550();   // 0x0000000140C06550
void sub_0000000140C086E0();   // 0x0000000140C086E0
void sub_000000014009B620(int nValue);   // 0x000000014009B620

struct Widget
{
    char aUnknown00[0x51];
    bool visible;                           // 0x51
};
struct UI;
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
extern UI* g_0000000141E076A8; // 0x0000000141E076A8

struct Request_1404794F0
{
    int nKind;                              // 0x00
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10

    Request_1404794F0() {}
};
int sub_0000000140BA7E90(void* pThis, int nValue, Request_1404794F0* pRequest);   // 0x0000000140BA7E90

extern int volatile g_0000000141E09D8C;   // 0x0000000141E09D8C
extern bool g_0000000141C813CB;   // 0x0000000141C813CB
extern bool g_0000000141C8146E;   // 0x0000000141C8146E

inline Widget* FindPanel_1404794F0(const char* szName)
{
    return g_0000000141E076A8 ? sub_0000000140620140(g_0000000141E076A8, szName) : nullptr;
}

// 0x00000001404794F0
void sub_00000001404794F0()
{
    if (g_0000000141E09D8C != 2)
        sub_0000000140747B30();
    sub_0000000140C06550();
    sub_00000001405F06C0(sub_00000001405EE970());
    Widget* pMenu = FindPanel_1404794F0("MainMenuPanel");
    Widget* pLobby = FindPanel_1404794F0("LobbyBackgroundPanel");
    if ((pMenu && pMenu->visible) || (pLobby && pLobby->visible))
    {
        Request_1404794F0 tRequest;
        tRequest.nKind = 0;
        tRequest.n08 = 0;
        tRequest.n10 = 0;
        if (sub_0000000140BA7E90((char*)sub_0000000140B8B7B0() + 0x545490, 0, &tRequest) != 2
            && g_0000000141C813CB && g_0000000141C8146E)
            sub_0000000140C086E0();
    }
    sub_000000014009B620(0);
}
