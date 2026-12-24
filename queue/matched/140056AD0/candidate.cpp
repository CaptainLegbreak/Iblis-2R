// A dynamic initializer: seeds a global state block from the saved value, clears the rest, and registers its destructor.
// It stands for the compiler-made initializer of that global.
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141549CD0();   // 0x0000000141549CD0

extern int g_0000000141D3AE1C;   // 0x0000000141D3AE1C

struct sub_0000000140056AD0_Pair
{
    void* pFirst;
    void* pSecond;
};

extern int g_0000000141DCC260;   // 0x0000000141DCC260
extern sub_0000000140056AD0_Pair g_0000000141DCC270;   // 0x0000000141DCC270
extern sub_0000000140056AD0_Pair g_0000000141DCC280;   // 0x0000000141DCC280
extern sub_0000000140056AD0_Pair g_0000000141DCC290;   // 0x0000000141DCC290
extern int g_0000000141DCC2A0;   // 0x0000000141DCC2A0
extern int g_0000000141DCC2F0;   // 0x0000000141DCC2F0

// 0x0000000140056AD0
void sub_0000000140056AD0()
{
    g_0000000141DCC260 = g_0000000141D3AE1C;
    g_0000000141DCC2A0 = 0;
    g_0000000141DCC2F0 = 0;
    g_0000000141DCC270 = {};
    g_0000000141DCC280 = {};
    g_0000000141DCC290 = {};
    atexit(sub_0000000141549CD0);
}
