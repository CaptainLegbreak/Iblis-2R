extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Table_1412A3170
{
    long long nGrowBy;      // 0x00
    void* pFirst;           // 0x08
    void* pSecond;          // 0x10
    float fScale;           // 0x18
};

void sub_000000014154C5A0();   // 0x000000014154C5A0
// iblis: differs the static's destructor; LTCG folded its this pointer to the global

extern Table_1412A3170 g_00000001425324C0;   // 0x00000001425324C0

struct Initializer_00000001412A3170
{
    Initializer_00000001412A3170()
    {
        g_00000001425324C0.fScale = 1.0f;
        g_00000001425324C0.pSecond = 0;
        g_00000001425324C0.pFirst = 0;
        g_00000001425324C0.nGrowBy = 8;
        atexit(sub_000000014154C5A0);
    }
};

// Returns the shared table, building it on first use.
// 0x00000001412A3170
Table_1412A3170* sub_00000001412A3170()
{
    static Initializer_00000001412A3170 s_tInit;
    return &g_00000001425324C0;
}
