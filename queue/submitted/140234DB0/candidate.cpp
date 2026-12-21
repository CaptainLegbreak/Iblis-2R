extern "C" int __cdecl atexit(void (__cdecl* pfnFunction)(void));
void sub_00000001415B29B0();   // 0x00000001415B29B0

struct Holder140234DB0
{
    void* pValue;
};

extern Holder140234DB0 g_0000000141F8D1F8;   // 0x0000000141F8D1F8

struct Initializer140234DB0
{
    Initializer140234DB0()
    {
        g_0000000141F8D1F8.pValue = 0;
        atexit(sub_00000001415B29B0);
    }
};

// Gives the shared holder, made empty on first use.
// 0x0000000140234DB0
Holder140234DB0* sub_0000000140234DB0()
{
    static Initializer140234DB0 s_Init;
    return &g_0000000141F8D1F8;
}
