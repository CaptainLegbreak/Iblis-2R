#include "D2Assert.h"

struct Unit;
Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
void sub_00000001400C7060();   // 0x00000001400C7060

extern int g_0000000141ED229C;   // 0x0000000141ED229C
extern int g_0000000141D6C360;   // 0x0000000141D6C360
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern int g_0000000141ED22CC;   // 0x0000000141ED22CC

// Stores the setting; when it is on and nothing overrides it, sets the mode to 2 and refreshes for the player.
// 0x00000001400C73C0
void sub_00000001400C73C0(int nValue)
{
    g_0000000141ED229C = nValue;
    if (nValue && !g_0000000141D6C360)
    {
        g_0000000141ED22CC = 2;
        Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
        D2_ASSERT(pPlayer);
        sub_00000001400C7060();
    }
}
