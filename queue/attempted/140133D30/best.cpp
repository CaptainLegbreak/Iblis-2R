struct Unit;
Unit* sub_000000014006B290(int);   // 0x000000014006B290
static int g_PlayerIndex;   // 0x0000000141DD2314

struct Session_140133D30
{
    int nMagic;                     // 0x00, 0x01020304 while valid
    char unk0x04[0x3C];
    void* p40;                      // 0x40
};
Session_140133D30* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
// iblis: differs this unit uses the type it needs of it

static void* g_0000000141DEBBA0;   // 0x0000000141DEBBA0
// iblis: differs the pointer itself; the other units wrap it in the slot of the old build
static int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
static float g_0000000141DEBBB0;   // 0x0000000141DEBBB0
static char g_0000000141DCF25F;   // 0x0000000141DCF25F

char* sub_00000001400BD800();   // 0x00000001400BD800
// iblis: differs this unit uses the type it needs of it
void sub_00000001400C0520(void* pFirst, void* pUnused, void* pSecond);   // 0x00000001400C0520
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_0000000140133B10();   // 0x0000000140133B10

// Stores the pointer and clears the timer; with the feature on the mode becomes 7 and the two panels are
// refreshed when the pointer changed, otherwise the mode is 3 with a pointer and 0 without. Then runs the update.
// 0x0000000140133D30
void sub_0000000140133D30(void* pNew)
{
    void* const pOld = g_0000000141DEBBA0;
    g_0000000141DEBBA0 = pNew;
    g_0000000141DEBBB0 = 0.0f;
    if (g_0000000141DCF25F)
    {
        g_0000000141DEBBA8 = 7;
        if (pOld != pNew)
        {
            char* pState = sub_00000001400BD800();
            if (g_0000000141DCF25F)
                sub_00000001400C0520(pState + 0x13F4, nullptr, pState + 0xDF40);
        }
    }
    else
    {
        g_0000000141DEBBA8 = 0;
        if (pNew)
            g_0000000141DEBBA8 = 3;
    }
    sub_0000000140133B10();
}
