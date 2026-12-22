struct Time_140B98730
{
    long long nSeconds;
    int nMicroseconds;
};
struct Timers_140B98730;
Time_140B98730 sub_0000000140B98730(Timers_140B98730* pTimers, int nEvent);   // 0x0000000140B98730

struct Session_140B81ED0;
struct Player_140B81ED0;
void sub_0000000140B81B30(Session_140B81ED0* pThis, Player_140B81ED0* pPlayer, void* pInfo);   // 0x0000000140B81B30
void sub_0000000140B80970(Session_140B81ED0* pThis, const void* pFormat, void* pName, const char* szAccount, int nFirst, int nSecond);   // 0x0000000140B80970
extern const char g_00000001417820F0[];   // 0x00000001417820F0

struct Player_140B81ED0
{
    char aPad000[0x68];
    int n068;                       // 0x068
    char aPad06C[0xB0 - 0x6C];
    void* pB0;                      // 0x0B0
    char aPad0B8[0xE0 - 0xB8];
    void* pE0;                      // 0x0E0
    char aPad0E8[0x100 - 0xE8];
    void* p100;                     // 0x100
    char aPad108[0x138 - 0x108];
    void* p138;                     // 0x138
    char aPad140[0x158 - 0x140];
    int n158;                       // 0x158
    char aPad15C[0x166 - 0x15C];
    char szAccount[0x1F0 - 0x166];  // 0x166
    void* pInfo;                    // 0x1F0
    char aPad1F8[0x3A0 - 0x1F8];
    bool bJoined;                   // 0x3A0
    char aPad3A1[3];
    bool b3A4;                      // 0x3A4
    bool b3A5;                      // 0x3A5
    char aPad3A6[6];
    bool b3AC;                      // 0x3AC
};

struct Session_140B81ED0
{
    char aPad0000[0xAE1];
    bool bLog;                      // 0xAE1
    char aPad0AE2[0x12B0 - 0xAE2];
    int nJoined;                    // 0x12B0
};

// Marks the player joined, stamps the join timer, records the player, logs the join line with the player's name
// field (chosen by the player's flags) when logging is on, and counts the join.
// 0x0000000140B81ED0
void sub_0000000140B81ED0(Session_140B81ED0* pThis, Player_140B81ED0* pPlayer, void* pUnused, bool* pChanged)
{
    pPlayer->bJoined = true;
    *pChanged = true;
    sub_0000000140B98730(reinterpret_cast<Timers_140B98730*>(pThis), 4);
    sub_0000000140B81B30(pThis, pPlayer, pPlayer->pInfo);
    if (pThis->bLog)
    {
        void* pName;
        if (pPlayer->b3A5)
            pName = pPlayer->p100;
        else if (pPlayer->b3A4)
            pName = pPlayer->p138;
        else if (pPlayer->b3AC)
            pName = pPlayer->pE0;
        else
            pName = pPlayer->pB0;
        sub_0000000140B80970(pThis, g_00000001417820F0, pName, pPlayer->szAccount, pPlayer->n158, pPlayer->n068);
    }
    ++pThis->nJoined;
}
