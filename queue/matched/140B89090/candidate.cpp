extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Table_140B89090
{
    long long nGrowBy;      // 0x00
    void* pFirst;           // 0x08
    void* pSecond;          // 0x10
    float fScale;           // 0x18
};

void sub_0000000141530F50();   // 0x0000000141530F50
// iblis: differs the static's destructor; LTCG folded its this pointer to the global

extern Table_140B89090 g_0000000141FCE4A0;   // 0x0000000141FCE4A0

struct Initializer_0000000140B89090
{
    Initializer_0000000140B89090()
    {
        g_0000000141FCE4A0.fScale = 1.0f;
        g_0000000141FCE4A0.pSecond = 0;
        g_0000000141FCE4A0.pFirst = 0;
        g_0000000141FCE4A0.nGrowBy = 8;
        atexit(sub_0000000141530F50);
    }
};

// Returns the shared table, building it on first use.
// 0x0000000140B89090
Table_140B89090* sub_0000000140B89090()
{
    static Initializer_0000000140B89090 s_tInit;
    return &g_0000000141FCE4A0;
}
