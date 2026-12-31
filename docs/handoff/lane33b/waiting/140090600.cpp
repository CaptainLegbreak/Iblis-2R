extern int g_0000000141DEBB30;   // 0x0000000141DEBB30
extern int g_0000000141DEBB34;   // 0x0000000141DEBB34
extern bool g_0000000141DDF001;   // 0x0000000141DDF001
extern bool g_0000000141DDF004;   // 0x0000000141DDF004
extern int g_000000014189D27C;   // 0x000000014189D27C
extern int g_0000000141DD23B8;   // 0x0000000141DD23B8
extern int g_0000000141DD2378;   // 0x0000000141DD2378
extern int g_0000000141DD2370;   // 0x0000000141DD2370
extern char g_0000000141DCF2EE;   // 0x0000000141DCF2EE
extern char g_0000000141DCF2EF;   // 0x0000000141DCF2EF

int sub_0000000140090380();   // 0x0000000140090380
int sub_00000001400609B0();   // 0x00000001400609B0
void sub_0000000140133DD0(void* p);   // 0x0000000140133DD0
void sub_0000000140125EE0(int nUnused, int nLeft, int nUnused2, int nRight, int nUnused3);   // 0x0000000140125EE0
// iblis: differs its body only names the four parameters it can see; the callers here keep the room for the fifth, the bottom

struct Position_140090600
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

static __forceinline void SetMousePosition_140090600(Position_140090600 tPosition)
{
    sub_0000000140133DD0(*reinterpret_cast<void**>(&tPosition));
}

static __forceinline void ResetView_140090600()
{
    g_0000000141DD2378 = 0;
    g_0000000141DD2370 = 0;
    g_0000000141DCF2EE = 0;
    g_0000000141DCF2EF = 0;
}

// Moves the picture to the side that the open panels leave free. The window's handle and the top and bottom are parameters that the callee
// doesn't read and that no caller sets: 0 stands for them.
static __forceinline void SetPanels_140090600(int nPanels)
{
    g_0000000141DD23B8 = nPanels;
    const int nQuarter = g_000000014189D27C / 4;
    switch (nPanels)
    {
    case 0:
        sub_0000000140125EE0(0, 0, 0, g_000000014189D27C, 0);
        break;
    case 1:
        sub_0000000140125EE0(0, -nQuarter, 0, g_000000014189D27C - nQuarter, 0);
        break;
    case 2:
        sub_0000000140125EE0(0, nQuarter, 0, g_000000014189D27C + nQuarter, 0);
        break;
    case 3:
        sub_0000000140125EE0(0, 0, 0, g_000000014189D27C, 0);
        ResetView_140090600();
    }
}

// Opens or closes the panel on the left, and moves the mouse with the picture.
// 0x0000000140090600
void sub_0000000140090600(bool bOpen, bool bMoveMouse)
{
    const int nX = g_0000000141DEBB30;
    const int nY = g_0000000141DEBB34;
    if (g_0000000141DDF001 || g_0000000141DDF004)
    {
        if (bOpen)
            SetPanels_140090600(3);
        else
            SetPanels_140090600(1);
        return;
    }
    const int nPanel = sub_0000000140090380();
    if (bOpen)
    {
        SetPanels_140090600(2);
        if (bMoveMouse && nX < sub_00000001400609B0() - nPanel)
            SetMousePosition_140090600({ nX + nPanel, nY });
        return;
    }
    SetPanels_140090600(0);
    if (bMoveMouse && nX > sub_00000001400609B0() / 2)
        SetMousePosition_140090600({ nX - nPanel, nY });
}
