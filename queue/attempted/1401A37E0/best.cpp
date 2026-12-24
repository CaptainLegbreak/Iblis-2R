// Hands a typed line to the input handler (repeating the shift key's state or the caller's flag); when it was taken,
// tells the context unless the caller asked otherwise, and resets the scrambled pointer, the timer and the mode.
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int nVirtKey);

// A pointer kept xor-and-offset scrambled in memory.
struct ScrambledPtr_1401A37E0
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
static ScrambledPtr_1401A37E0 g_0000000141DEBBA0;   // 0x0000000141DEBBA0
// iblis: differs the same object under the type this unit uses
static int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
static float g_0000000141DEBBB0;   // 0x0000000141DEBBB0
static char g_0000000141DCF25F;   // 0x0000000141DCF25F

char* sub_00000001400BD800();   // 0x00000001400BD800
// iblis: differs this unit uses the type it needs of it
void sub_00000001400C0520(void* pFirst, void* pUnused, void* pSecond);   // 0x00000001400C0520
void sub_0000000140133B10();   // 0x0000000140133B10

static bool g_0000000141DEBB2C;   // 0x0000000141DEBB2C
static bool g_0000000141DEBB2D;   // 0x0000000141DEBB2D
extern void* g_0000000141E076B0;   // 0x0000000141E076B0

int sub_000000014014B670(void* pContext, const char* szText, int nMode, bool bShift, int bQuiet, bool bLast);   // 0x000000014014B670
void sub_000000014014EFD0(void* pContext, void* pUnused, int* pValue);   // 0x000000014014EFD0

inline void Reset()
{
    g_0000000141DEBBB0 = 0.0f;
    if (g_0000000141DCF25F)
    {
        void* pOld = g_0000000141DEBBA0.Exchange(nullptr);
        g_0000000141DEBB2D = false;
        g_0000000141DEBB2C = false;
        g_0000000141DEBBA8 = 7;
        if (pOld)
        {
            char* pState = sub_00000001400BD800();
            if (g_0000000141DCF25F)
                sub_00000001400C0520(pState + 0x13F4, nullptr, pState + 0xDF40);
        }
    }
    else
    {
        g_0000000141DEBBA0.nValue = ScrambledPtr_1401A37E0::Scramble(0);
        g_0000000141DEBBA8 = 0;
    }
    sub_0000000140133B10();
}

// 0x00000001401A37E0
void sub_00000001401A37E0(void* pUnused, void* pContext, const char* szText, unsigned char nMode, bool bQuiet, bool bShift)
{
    if (!szText)
        return;
    const int nQuiet = bQuiet;
    const unsigned int nKey = GetKeyState(0x10); const bool bRepeat = (nKey & 0x8000) || bShift;
    if (!sub_000000014014B670(pContext, szText, nMode, bRepeat, nQuiet, false))
        return;
    if (!bQuiet)
    {
        void* pJunk;
        *(int*)&pUnused = 4;
        sub_000000014014EFD0(g_0000000141E076B0, pJunk, (int*)&pUnused);
    }
    Reset();
}
