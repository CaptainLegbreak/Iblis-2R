extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Table_140C03B10
{
    long long nGrowBy;      // 0x00
    void* pFirst;           // 0x08
    void* pSecond;          // 0x10
    float fScale;           // 0x18
};

void sub_00000001415BF6F0();   // 0x00000001415BF6F0
// iblis: differs the static's destructor; LTCG folded its this pointer to the global

extern Table_140C03B10 g_00000001420BDB60;   // 0x00000001420BDB60
// iblis: differs the table object itself; the destructor unit only needs its address

struct Initializer_0000000140C03B10
{
    Initializer_0000000140C03B10()
    {
        g_00000001420BDB60.fScale = 1.0f;
        g_00000001420BDB60.pSecond = 0;
        g_00000001420BDB60.pFirst = 0;
        g_00000001420BDB60.nGrowBy = 8;
        atexit(sub_00000001415BF6F0);
    }
};

// Returns the shared table, building it on first use.
// 0x0000000140C03B10
Table_140C03B10* sub_0000000140C03B10()
{
    static Initializer_0000000140C03B10 s_tInit;
    return &g_00000001420BDB60;
}
