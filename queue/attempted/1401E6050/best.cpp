// Hands a typed line to the input handler (repeating the shift key's state or the caller's flag); when it was taken,
// tells the context unless the caller asked otherwise, and resets the scrambled pointer, the timer and the mode.
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int nVirtKey);

// A pointer kept xor-and-offset scrambled in memory.
struct ScrambledPtr_1401E6050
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
static ScrambledPtr_1401E6050 g_00000001419E95B8;   // 0x00000001419E95B8
// iblis: differs the same object under the type this unit uses
static int g_00000001419E95C0;   // 0x00000001419E95C0
static float g_00000001419E95C8;   // 0x00000001419E95C8
static char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

char* sub_00000001400D4F90();   // 0x00000001400D4F90
// iblis: differs this unit uses the type it needs of it
void sub_00000001400D7D30(void* pFirst, void* pUnused, void* pSecond);   // 0x00000001400D7D30
void sub_000000014015EF90();   // 0x000000014015EF90

static bool g_0000000141EDADCC;   // 0x0000000141EDADCC
static bool g_0000000141EDADCD;   // 0x0000000141EDADCD
extern void* g_0000000141EF6918;   // 0x0000000141EF6918

int sub_000000014017B1B0(void* pContext, const char* szText, int nMode, bool bShift, int bQuiet, bool bLast);   // 0x000000014017B1B0
void sub_0000000140183930(void* pContext, void* pUnused, int* pValue);   // 0x0000000140183930

inline void Reset()
{
    g_00000001419E95C8 = 0.0f;
    if (g_0000000141EBE4B7)
    {
        void* pOld = g_00000001419E95B8.Exchange(nullptr);
        g_0000000141EDADCD = false;
        g_0000000141EDADCC = false;
        g_00000001419E95C0 = 7;
        if (pOld)
        {
            char* pState = sub_00000001400D4F90();
            if (g_0000000141EBE4B7)
                sub_00000001400D7D30(pState + 0x13F4, nullptr, pState + 0xDF40);
        }
    }
    else
    {
        g_00000001419E95B8.nValue = ScrambledPtr_1401E6050::Scramble(0);
        g_00000001419E95C0 = 0;
    }
    sub_000000014015EF90();
}

// 0x00000001401E6050
void sub_00000001401E6050(void* pUnused, void* pContext, const char* szText, unsigned char nMode, bool bQuiet, bool bShift)
{
    if (!szText)
        return;
    const int nQuiet = bQuiet;
    const unsigned int nKey = GetKeyState(0x10); const bool bRepeat = (nKey & 0x8000) || bShift;
    if (!sub_000000014017B1B0(pContext, szText, nMode, bRepeat, nQuiet, false))
        return;
    if (!bQuiet)
    {
        void* pJunk;
        *(int*)&pUnused = 4;
        sub_0000000140183930(g_0000000141EF6918, pJunk, (int*)&pUnused);
    }
    Reset();
}
