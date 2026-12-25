// 0x000000014006EAB0  quit request: remember the player's stat 12, pick whether the player died (for the exit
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
    unsigned int flags;       // 0x124
    unsigned int secondaryFlags;     // 0x128
    char pad12c[0x1bd - 0x12c];
    unsigned char tableIndex;   // 0x1BD
};
struct Registry_140B8B7B0 { char pad[0x515f49]; bool bReady; };
struct Setting_0000000140093760;
struct sub_00000001407B2D20_Pipe;

Unit* sub_000000014006B290(unsigned int);                                          // 0x000000014006B290
StatRecord* sub_00000001400DD5D0(unsigned char, int);                     // 0x00000001400DD5D0
int sub_000000014020BB00(StatList*, int, StatRecord*);                    // 0x000000014020BB00
Registry_140B8B7B0* sub_0000000140B8B7B0();                               // 0x0000000140B8B7B0
void sub_0000000140B89FC0();                                              // 0x0000000140B89FC0
void sub_0000000140B87E20(bool bDied);                                    // 0x0000000140B87E20
Setting_0000000140093760* sub_0000000140142770();                         // 0x0000000140142770
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);               // 0x00000001407B2D20
// iblis: differs the result is tested here
void sub_00000001405EB330();                                              // 0x00000001405EB330
extern int g_PlayerIndex;                                            // 0x0000000141DD2314
extern char g_0000000141C78748;                                           // 0x0000000141C78748
struct Options_14006EAB0
{
    unsigned short nUnknown0 : 2;
    unsigned short bEnabled : 1;
    unsigned short nUnknown3 : 13;
};
extern unsigned short g_0000000141C7874C;                                // 0x0000000141C7874C
extern HWND__* g_0000000141E07BB8;                                        // 0x0000000141E07BB8
extern int g_0000000141DD238C;                                            // 0x0000000141DD238C
extern int g_00000001418E5104;                                            // 0x00000001418E5104
extern "C" __declspec(dllimport) int __stdcall PostMessageW(HWND__* hWnd, unsigned int Msg, unsigned long long wParam, long long lParam);

inline int GetBaseStat_14006EAB0(Unit* unit, int nStat)
{
    StatRecord* record = sub_00000001400DD5D0(unit->tableIndex, nStat);
    if (!record)
        return 0;
    StatList* stats = unit->stats;
    if (!stats)
        return 0;
    return sub_000000014020BB00(stats, nStat << 16, record);
}

inline bool IsDead_14006EAB0(Unit* unit)
{
    if (unit->flags & 0x10000)
        return true;
    switch (unit->type)
    {
    case 0:
        return unit->mode == 0 || unit->mode == 0x11;
    case 1:
        return unit->mode == 0 || unit->mode == 0xC;
    default:
        if (unit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}

// 0x000000014006EAB0
void sub_000000014006EAB0()
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return;
    g_0000000141C78748 = (char)GetBaseStat_14006EAB0(pPlayer, 12);
    if (!sub_0000000140B8B7B0()->bReady)
        sub_0000000140B89FC0();
    sub_0000000140B87E20(IsDead_14006EAB0(pPlayer) && static_cast<unsigned char>(reinterpret_cast<const Options_14006EAB0*>(&g_0000000141C7874C)->bEnabled));
    g_00000001418E5104 = 0;
    PostMessageW(g_0000000141E07BB8, 0x112, 0xF060, 0);
    g_0000000141DD238C = 1;
    if (sub_00000001407B2D20(reinterpret_cast<sub_00000001407B2D20_Pipe*>(sub_0000000140142770())))
        sub_00000001405EB330();
}
