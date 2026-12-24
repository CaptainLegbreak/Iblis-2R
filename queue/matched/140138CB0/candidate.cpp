extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
// The object built at first use: a flag and four pointers, all cleared.
struct Object_140138CB0
{
    bool b00;    // 0x00
    void* p08;   // 0x08
    void* p10;   // 0x10
    void* p18;   // 0x18
    void* p20;   // 0x20
};

extern Object_140138CB0 g_0000000141E9AD08;   // 0x0000000141E9AD08

void sub_00000001415225F0();   // 0x00000001415225F0
// iblis: differs the static's destructor ; LTCG folded its this pointer to the global

struct Initializer_140138CB0
{
    Initializer_140138CB0()
    {
        g_0000000141E9AD08.b00 = false;
        g_0000000141E9AD08.p08 = nullptr;
        g_0000000141E9AD08.p10 = nullptr;
        g_0000000141E9AD08.p18 = nullptr;
        g_0000000141E9AD08.p20 = nullptr;
        atexit(sub_00000001415225F0);
    }
};

// Returns the object, clearing it and registering its destructor at exit on first use.
// 0x0000000140138CB0
Object_140138CB0* sub_0000000140138CB0()
{
    static Initializer_140138CB0 s_tInit;
    return &g_0000000141E9AD08;
}
