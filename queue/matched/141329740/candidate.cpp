extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Table_141329740
{
    long long nGrowBy;      // 0x00
    void* pFirst;           // 0x08
    void* pSecond;          // 0x10
    float fScale;           // 0x18
};

void sub_00000001415DADC0();   // 0x00000001415DADC0
// iblis: differs the static's destructor; LTCG folded its this pointer to the global

extern char g_0000000142622028[];   // 0x0000000142622028
// iblis: differs the table object itself; the destructor unit only needs its address

struct Initializer_0000000141329740
{
    Initializer_0000000141329740()
    {
        (*(Table_141329740*)g_0000000142622028).fScale = 1.0f;
        (*(Table_141329740*)g_0000000142622028).pSecond = 0;
        (*(Table_141329740*)g_0000000142622028).pFirst = 0;
        (*(Table_141329740*)g_0000000142622028).nGrowBy = 8;
        atexit(sub_00000001415DADC0);
    }
};

// Returns the shared table, building it on first use.
// 0x0000000141329740
Table_141329740* sub_0000000141329740()
{
    static Initializer_0000000141329740 s_tInit;
    return ((Table_141329740*)g_0000000142622028);
}
