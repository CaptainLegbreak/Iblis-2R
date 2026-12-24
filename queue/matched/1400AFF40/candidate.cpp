#include "D2Assert.h"

struct Unit;
Unit* sub_000000014006B290(int);   // 0x000000014006B290
void sub_00000001400AFBE0();   // 0x00000001400AFBE0

extern int g_0000000141DE2FC4;   // 0x0000000141DE2FC4
extern int g_0000000141C7D154;   // 0x0000000141C7D154
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141DE2FF4;   // 0x0000000141DE2FF4

// Stores the setting; when it is on and nothing overrides it, sets the mode to 2 and refreshes for the player.
// 0x00000001400AFF40
void sub_00000001400AFF40(int nValue)
{
    g_0000000141DE2FC4 = nValue;
    if (nValue && !g_0000000141C7D154)
    {
        g_0000000141DE2FF4 = 2;
        Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
        D2_ASSERT(pPlayer);
        sub_00000001400AFBE0();
    }
}
