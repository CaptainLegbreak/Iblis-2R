extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Table_140170A90
{
    long long nGrowBy;      // 0x00
    void* pFirst;           // 0x08
    void* pSecond;          // 0x10
    float fScale;           // 0x18
};

void sub_00000001415B0E60();   // 0x00000001415B0E60
// iblis: differs the static's destructor; LTCG folded its this pointer to the global

extern char g_0000000141F8ACD0[];   // 0x0000000141F8ACD0
// iblis: differs the table object itself; the destructor unit only needs its address

struct Initializer_0000000140170A90
{
    Initializer_0000000140170A90()
    {
        (*(Table_140170A90*)g_0000000141F8ACD0).fScale = 1.0f;
        (*(Table_140170A90*)g_0000000141F8ACD0).pSecond = 0;
        (*(Table_140170A90*)g_0000000141F8ACD0).pFirst = 0;
        (*(Table_140170A90*)g_0000000141F8ACD0).nGrowBy = 8;
        atexit(sub_00000001415B0E60);
    }
};

// Returns the shared table, building it on first use.
// 0x0000000140170A90
Table_140170A90* sub_0000000140170A90()
{
    static Initializer_0000000140170A90 s_tInit;
    return ((Table_140170A90*)g_0000000141F8ACD0);
}
