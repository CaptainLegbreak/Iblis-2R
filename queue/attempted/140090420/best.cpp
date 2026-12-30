extern int g_0000000141DEBB30;   // 0x0000000141DEBB30
extern int g_0000000141DEBB34;   // 0x0000000141DEBB34
extern int g_000000014189D27C;   // 0x000000014189D27C
extern int g_0000000141DD23B8;   // 0x0000000141DD23B8
extern int g_0000000141DD2378;   // 0x0000000141DD2378
extern int g_0000000141DD2370;   // 0x0000000141DD2370
extern char g_0000000141DCF2EE;   // 0x0000000141DCF2EE
extern char g_0000000141DCF2EF;   // 0x0000000141DCF2EF
extern bool g_0000000141DDF002;   // 0x0000000141DDF002
extern bool g_0000000141DDF00B;   // 0x0000000141DDF00B
extern bool g_0000000141DDF00D;   // 0x0000000141DDF00D
extern bool g_0000000141DDF00E;   // 0x0000000141DDF00E
extern bool g_0000000141DDF00F;   // 0x0000000141DDF00F
extern bool g_0000000141DDF013;   // 0x0000000141DDF013
extern bool g_0000000141DDF015;   // 0x0000000141DDF015
extern bool g_0000000141DDF016;   // 0x0000000141DDF016
extern char g_0000000141DDF018;   // 0x0000000141DDF018
extern bool g_0000000141DDF019;   // 0x0000000141DDF019
extern bool g_0000000141DDF01E;   // 0x0000000141DDF01E
struct Map_1400932B0;
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
unsigned char sub_00000001400932B0(const Map_1400932B0* pMap, unsigned long long nKey);   // 0x00000001400932B0
void sub_0000000140125EE0(int nUnused, int nLeft, int nUnused2, int nRight);   // 0x0000000140125EE0
int sub_0000000140090380();   // 0x0000000140090380
int sub_00000001400609B0();   // 0x00000001400609B0
struct Position_140090420
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
void sub_0000000140133DD0(Position_140090420 tPosition);   // 0x0000000140133DD0
// iblis: differs the position goes by value, both numbers in one register

// Moves the picture of the world aside for the panels that are open: 1 to the left, 2 to the right, 3 with panels on both sides.
inline void SetScreenMode(int nMode)
{
    g_0000000141DD23B8 = nMode;
    const int nQuarter = g_000000014189D27C / 4;
    switch (nMode)
    {
    case 0:
        sub_0000000140125EE0(0, 0, 0, g_000000014189D27C);
        break;
    case 1:
        sub_0000000140125EE0(0, -nQuarter, 0, g_000000014189D27C - nQuarter);
        break;
    case 2:
        sub_0000000140125EE0(0, nQuarter, 0, g_000000014189D27C + nQuarter);
        break;
    case 3:
        sub_0000000140125EE0(0, 0, 0, g_000000014189D27C);
        g_0000000141DD2378 = 0;
        g_0000000141DD2370 = 0;
        g_0000000141DCF2EE = 0;
        g_0000000141DCF2EF = 0;
    }
}

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again.
__forceinline void DroppedBuffer(int n)
{
    char aBuffer[32];
    aBuffer[n & 7] = 0;
}

// Sets the picture for a panel that opens or closes on one side, and keeps the pointer over the same place of it.
// 0x0000000140090420
void sub_0000000140090420(unsigned char bOpen, unsigned char bMovePointer)
{
    DroppedBuffer(3);
    const int nX = g_0000000141DEBB30;
    const int nY = g_0000000141DEBB34;
    const bool bGamepadPanel = g_0000000141DDF016 && sub_00000001400932B0(static_cast<const Map_1400932B0*>(g_0000000141E076B0), 0x58A6C9ACC4942E9Cull) != 0;
    if (g_0000000141DDF002 || g_0000000141DDF013 || g_0000000141DDF00E || g_0000000141DDF00F || g_0000000141DDF01E || g_0000000141DDF015 || bGamepadPanel
        || g_0000000141DDF00B || g_0000000141DDF019 || g_0000000141DDF018 || g_0000000141DDF00D)
    {
        if (bOpen)
            SetScreenMode(3);
        else
            SetScreenMode(2);
        return;
    }
    const int nMove = sub_0000000140090380();
    if (bOpen)
    {
        SetScreenMode(1);
        if (bMovePointer && nX > nMove)
            sub_0000000140133DD0({ nX - nMove, nY });
        return;
    }
    SetScreenMode(0);
    if (bMovePointer && nX < sub_00000001400609B0() / 2)
        sub_0000000140133DD0({ nX + nMove, nY });
}
