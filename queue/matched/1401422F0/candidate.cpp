extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Table_1401422F0
{
    long long nGrowBy;      // 0x00
    void* pFirst;           // 0x08
    void* pSecond;          // 0x10
    float fScale;           // 0x18
};

void sub_00000001415226E0();   // 0x00000001415226E0
// iblis: differs the static's destructor; LTCG folded its this pointer to the global

extern Table_1401422F0 g_0000000141E9B8C0;   // 0x0000000141E9B8C0

struct Initializer_00000001401422F0
{
    Initializer_00000001401422F0()
    {
        g_0000000141E9B8C0.fScale = 1.0f;
        g_0000000141E9B8C0.pSecond = 0;
        g_0000000141E9B8C0.pFirst = 0;
        g_0000000141E9B8C0.nGrowBy = 8;
        atexit(sub_00000001415226E0);
    }
};

// Returns the shared table, building it on first use.
// 0x00000001401422F0
Table_1401422F0* sub_00000001401422F0()
{
    static Initializer_00000001401422F0 s_tInit;
    return &g_0000000141E9B8C0;
}
