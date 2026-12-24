extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Table_14006EA00
{
    long long nGrowBy;      // 0x00
    void* pFirst;           // 0x08
    void* pSecond;          // 0x10
    float fScale;           // 0x18
};

void sub_000000014151F1F0();   // 0x000000014151F1F0
// iblis: differs the static's destructor; LTCG folded its this pointer to the global

extern Table_14006EA00 g_0000000141E82958;   // 0x0000000141E82958

struct Initializer_000000014006EA00
{
    Initializer_000000014006EA00()
    {
        g_0000000141E82958.fScale = 1.0f;
        g_0000000141E82958.pSecond = 0;
        g_0000000141E82958.pFirst = 0;
        g_0000000141E82958.nGrowBy = 8;
        atexit(sub_000000014151F1F0);
    }
};

// Returns the shared table, building it on first use.
// 0x000000014006EA00
Table_14006EA00* sub_000000014006EA00()
{
    static Initializer_000000014006EA00 s_tInit;
    return &g_0000000141E82958;
}
