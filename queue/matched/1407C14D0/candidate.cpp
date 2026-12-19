extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct __declspec(align(16)) Global_1407C14D0
{
    bool bEnabled;                  // 0x000
    void* pData;                    // 0x008
    unsigned long long nCount;      // 0x010
    unsigned long long nCapacity;   // 0x018, top bit set while pData is the inline storage
    char aStorage[0x180];           // 0x020
    void* pUnknown1A0;              // 0x1A0
    const void* pTable;             // 0x1A8
    void* pUnknown1B0;              // 0x1B0
    void* pUnknown1B8;              // 0x1B8
    void* pUnknown1C0;              // 0x1C0
    void* pUnknown1C8;              // 0x1C8
    void* pUnknown1D0;              // 0x1D0
};

extern const char g_0000000141753F80[];   // 0x0000000141753F80

void sub_00000001415B9BB0();   // 0x00000001415B9BB0
// iblis: differs the static's destructor; LTCG folded its this pointer to the global

extern Global_1407C14D0 g_0000000142067CE0;   // 0x0000000142067CE0
// iblis: differs the object itself; the destructor unit only needs its address

struct Initializer_00000001407C14D0
{
    Initializer_00000001407C14D0()
    {
        g_0000000142067CE0.bEnabled = true;
        g_0000000142067CE0.pData = g_0000000142067CE0.aStorage;
        g_0000000142067CE0.nCount = 0;
        g_0000000142067CE0.nCapacity = 0x8000000000000010ULL;
        g_0000000142067CE0.pUnknown1A0 = 0;
        g_0000000142067CE0.pTable = g_0000000141753F80;
        g_0000000142067CE0.pUnknown1B0 = 0;
        g_0000000142067CE0.pUnknown1B8 = 0;
        g_0000000142067CE0.pUnknown1C0 = 0;
        g_0000000142067CE0.pUnknown1D0 = 0;
        atexit(sub_00000001415B9BB0);
    }
};

// Returns the shared object, building it on first use.
// 0x00000001407C14D0
Global_1407C14D0* sub_00000001407C14D0()
{
    static Initializer_00000001407C14D0 s_tInit;
    return &g_0000000142067CE0;
}
