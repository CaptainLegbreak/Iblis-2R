struct Unit;
Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
static int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Session_14015F290
{
    int nMagic;                     // 0x00, 0x01020304 while valid
    char unk0x04[0x3C];
    void* p40;                      // 0x40
};
Session_14015F290* sub_000000014027D6D0(Unit* pUnit);   // 0x000000014027D6D0
// iblis: differs this unit uses the type it needs of it

// A pointer kept xor-and-offset scrambled in memory.
struct ScrambledPtr_14015F290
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
static ScrambledPtr_14015F290 g_00000001419E95B8;   // 0x00000001419E95B8
// iblis: differs the same object under the type this unit uses
static volatile int g_00000001419E95C0;   // 0x00000001419E95C0
static float g_00000001419E95C8;   // 0x00000001419E95C8
static char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

char* sub_00000001400D4F90();   // 0x00000001400D4F90
// iblis: differs this unit uses the type it needs of it
void sub_00000001400D7D30(void* pFirst, void* pUnused, void* pSecond);   // 0x00000001400D7D30
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_000000014015EF90();   // 0x000000014015EF90

// Stores the scrambled pointer and clears the timer; with the feature on the mode becomes 7 and the two panels are
// refreshed when the pointer changed, otherwise the mode is 3 with a pointer and 0 without. Then runs the update.
// 0x000000014015F290
void sub_000000014015F290(void* pNew)
{
    ScrambledPtr_14015F290 tOld = g_00000001419E95B8;
    g_00000001419E95B8.nValue = ScrambledPtr_14015F290::Scramble(reinterpret_cast<unsigned long long>(pNew));
    g_00000001419E95C8 = 0.0f;
    if (g_0000000141EBE4B7)
    {
        g_00000001419E95C0 = 7;
        if (reinterpret_cast<void*>(ScrambledPtr_14015F290::Unscramble(tOld.nValue)) != pNew)
        {
            char* pState = sub_00000001400D4F90();
            if (g_0000000141EBE4B7)
                sub_00000001400D7D30(pState + 0x13F4, nullptr, pState + 0xDF40);
        }
    }
    else
    {
        g_00000001419E95C0 = 0;
        if (pNew)
            g_00000001419E95C0 = 3;
    }
    sub_000000014015EF90();
}
