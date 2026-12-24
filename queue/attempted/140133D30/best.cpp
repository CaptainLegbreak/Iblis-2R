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

// A pointer kept xor-and-offset scrambled in memory.
struct ScrambledPtr_140133D30
{
    unsigned long long nValue;

    static unsigned long long Scramble(unsigned long long n) { return (n - 0x2E146168FAE811E3ull) ^ 0xE0A9CE9A68C4DDF4ull; }
    static unsigned long long Unscramble(unsigned long long n) { return (n ^ 0xE0A9CE9A68C4DDF4ull) + 0x2E146168FAE811E3ull; }

    void* Exchange(void* pNew)
    {
        unsigned long long nOld = nValue;
        nValue = Scramble(reinterpret_cast<unsigned long long>(pNew));
        return reinterpret_cast<void*>(Unscramble(nOld));
    }
};
static ScrambledPtr_140133D30 g_0000000141DEBBA0;   // 0x0000000141DEBBA0
// iblis: differs the same object under the type this unit uses
static volatile int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
static float g_0000000141DEBBB0;   // 0x0000000141DEBBB0
static char g_0000000141DCF25F;   // 0x0000000141DCF25F

char* sub_00000001400BD800();   // 0x00000001400BD800
// iblis: differs this unit uses the type it needs of it
void sub_00000001400C0520(void* pFirst, void* pUnused, void* pSecond);   // 0x00000001400C0520
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_0000000140133B10();   // 0x0000000140133B10

// Stores the scrambled pointer and clears the timer; with the feature on the mode becomes 7 and the two panels are
// refreshed when the pointer changed, otherwise the mode is 3 with a pointer and 0 without. Then runs the update.
// 0x0000000140133D30
void sub_0000000140133D30(void* pNew)
{
    ScrambledPtr_140133D30 tOld = g_0000000141DEBBA0;
    g_0000000141DEBBA0.nValue = ScrambledPtr_140133D30::Scramble(reinterpret_cast<unsigned long long>(pNew));
    g_0000000141DEBBB0 = 0.0f;
    if (g_0000000141DCF25F)
    {
        g_0000000141DEBBA8 = 7;
        if (reinterpret_cast<void*>(ScrambledPtr_140133D30::Unscramble(tOld.nValue)) != pNew)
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
