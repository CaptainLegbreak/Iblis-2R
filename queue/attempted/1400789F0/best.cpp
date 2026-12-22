// 0x00000001400789F0  quit request: remember the player's stat 12, pick whether the player died (for the exit
// screen), close the window and, if the pipe is up, run the shutdown
struct StatList;
struct StatRecord;
struct HWND__;
struct Unit
{
    int type;                   // 0x00
    unsigned classId;           // 0x04
    char pad08[4];
    int mode;                   // 0x0C
    char pad10[0x78];
    StatList* stats;            // 0x88
    char pad90[0x124 - 0x90];
    unsigned int dwFlags;       // 0x124
    unsigned int dwFlagsEx;     // 0x128
    char pad12c[0x1bd - 0x12c];
    unsigned char tableIndex;   // 0x1BD
};
struct Registry_140C062C0 { char pad[0x51641a]; bool bReady; };
struct Setting_00000001400A4060;
struct sub_0000000140823E40_Pipe;

Unit* sub_0000000140073B10(int);                                          // 0x0000000140073B10
StatRecord* sub_00000001400F94C0(unsigned char, int);                     // 0x00000001400F94C0
int sub_0000000140250EA0(StatList*, int, StatRecord*);                    // 0x0000000140250EA0
Registry_140C062C0* sub_0000000140C062C0();                               // 0x0000000140C062C0
void sub_0000000140C04A40();                                              // 0x0000000140C04A40
void sub_0000000140C02A10(bool bDied);                                    // 0x0000000140C02A10
Setting_00000001400A4060* sub_0000000140170F10();                         // 0x0000000140170F10
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);               // 0x0000000140823E40
// iblis: differs the result is tested here
void sub_000000014065AC80();                                              // 0x000000014065AC80
extern int g_0000000141EBE5EC;                                            // 0x0000000141EBE5EC
extern char g_0000000141D67959;                                           // 0x0000000141D67959
extern volatile unsigned char g_0000000141D6795D;                                // 0x0000000141D6795D
extern HWND__* g_0000000141EF6E20;                                        // 0x0000000141EF6E20
extern int g_0000000141EC1664;                                            // 0x0000000141EC1664
extern int g_00000001419D40E4;                                            // 0x00000001419D40E4
extern "C" __declspec(dllimport) int __stdcall PostMessageW(HWND__* hWnd, unsigned int Msg, unsigned long long wParam, long long lParam);

inline int GetBaseStat_1400789F0(Unit* unit, int nStat)
{
    StatRecord* record = sub_00000001400F94C0(unit->tableIndex, nStat);
    if (!record)
        return 0;
    StatList* stats = unit->stats;
    if (!stats)
        return 0;
    return sub_0000000140250EA0(stats, nStat << 16, record);
}

inline bool IsDead_1400789F0(Unit* unit)
{
    if (unit->dwFlags & 0x10000)
        return true;
    switch (unit->type)
    {
    case 0:
        return unit->mode == 0 || unit->mode == 0x11;
    case 1:
        return unit->mode == 0 || unit->mode == 0xC;
    default:
        if (unit->dwFlagsEx & 0x4000000)
            return true;
        return false;
    }
}

// 0x00000001400789F0
void sub_00000001400789F0()
{
    Unit* pPlayer = sub_0000000140073B10(g_0000000141EBE5EC);
    if (!pPlayer)
        return;
    g_0000000141D67959 = (char)GetBaseStat_1400789F0(pPlayer, 12);
    if (!sub_0000000140C062C0()->bReady)
        sub_0000000140C04A40();
    sub_0000000140C02A10(IsDead_1400789F0(pPlayer) && ((g_0000000141D6795D >> 2) & 1));
    g_00000001419D40E4 = 0;
    PostMessageW(g_0000000141EF6E20, 0x112, 0xF060, 0);
    g_0000000141EC1664 = 1;
    if (sub_0000000140823E40(reinterpret_cast<sub_0000000140823E40_Pipe*>(sub_0000000140170F10())))
        sub_000000014065AC80();
}
