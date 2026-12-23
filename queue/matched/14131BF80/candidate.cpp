extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
// The object built at first use, all pointers cleared.
struct Object_14131BF80
{
    void* p00;   // 0x00
    void* p08;   // 0x08
    void* p10;   // 0x10
    void* p18;   // 0x18
    void* p20;   // 0x20
    void* p28;   // 0x28
    void* p30;   // 0x30
};

extern char g_0000000142621FC0[];   // 0x0000000142621FC0
// iblis: differs this unit builds the object there; the other unit only takes its address

void sub_00000001415DAC60();   // 0x00000001415DAC60
// iblis: differs the static's destructor ; LTCG folded its this pointer to the global

struct Initializer_14131BF80
{
    Initializer_14131BF80()
    {
        (*(Object_14131BF80*)g_0000000142621FC0).p00 = nullptr;
        (*(Object_14131BF80*)g_0000000142621FC0).p08 = nullptr;
        (*(Object_14131BF80*)g_0000000142621FC0).p10 = nullptr;
        (*(Object_14131BF80*)g_0000000142621FC0).p18 = nullptr;
        (*(Object_14131BF80*)g_0000000142621FC0).p20 = nullptr;
        (*(Object_14131BF80*)g_0000000142621FC0).p28 = nullptr;
        (*(Object_14131BF80*)g_0000000142621FC0).p30 = nullptr;
        atexit(sub_00000001415DAC60);
    }
};

// Returns the object, clearing it and registering its destructor at exit on first use.
// 0x000000014131BF80
Object_14131BF80* sub_000000014131BF80()
{
    static Initializer_14131BF80 s_tInit;
    return ((Object_14131BF80*)g_0000000142621FC0);
}
