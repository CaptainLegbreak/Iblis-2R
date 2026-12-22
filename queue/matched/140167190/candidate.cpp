extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
// The object built at first use: a flag and four pointers, all cleared.
struct Object_140167190
{
    bool b00;    // 0x00
    void* p08;   // 0x08
    void* p10;   // 0x10
    void* p18;   // 0x18
    void* p20;   // 0x20
};

extern Object_140167190 g_0000000141F8A118;   // 0x0000000141F8A118

void sub_00000001415B0D70();   // 0x00000001415B0D70
// iblis: differs the static's destructor ; LTCG folded its this pointer to the global

struct Initializer_140167190
{
    Initializer_140167190()
    {
        g_0000000141F8A118.b00 = false;
        g_0000000141F8A118.p08 = nullptr;
        g_0000000141F8A118.p10 = nullptr;
        g_0000000141F8A118.p18 = nullptr;
        g_0000000141F8A118.p20 = nullptr;
        atexit(sub_00000001415B0D70);
    }
};

// Returns the object, clearing it and registering its destructor at exit on first use.
// 0x0000000140167190
Object_140167190* sub_0000000140167190()
{
    static Initializer_140167190 s_tInit;
    return &g_0000000141F8A118;
}
