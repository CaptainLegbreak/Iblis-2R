extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
// The object built at first use, all pointers cleared.
struct Object_1412959D0
{
    void* p00;   // 0x00
    void* p08;   // 0x08
    void* p10;   // 0x10
    void* p18;   // 0x18
    void* p20;   // 0x20
    void* p28;   // 0x28
    void* p30;   // 0x30
};

extern Object_1412959D0 g_0000000142532458;   // 0x0000000142532458

void sub_000000014154C440();   // 0x000000014154C440
// iblis: differs the static's destructor ; LTCG folded its this pointer to the global

struct Initializer_1412959D0
{
    Initializer_1412959D0()
    {
        g_0000000142532458.p00 = nullptr;
        g_0000000142532458.p08 = nullptr;
        g_0000000142532458.p10 = nullptr;
        g_0000000142532458.p18 = nullptr;
        g_0000000142532458.p20 = nullptr;
        g_0000000142532458.p28 = nullptr;
        g_0000000142532458.p30 = nullptr;
        atexit(sub_000000014154C440);
    }
};

// Returns the object, clearing it and registering its destructor at exit on first use.
// 0x00000001412959D0
Object_1412959D0* sub_00000001412959D0()
{
    static Initializer_1412959D0 s_tInit;
    return &g_0000000142532458;
}
