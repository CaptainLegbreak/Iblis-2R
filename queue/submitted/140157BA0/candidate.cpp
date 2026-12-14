extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};

struct UI
{
    unsigned char reserved[0xD9];
    bool bD9;   // 0xD9
};

void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
void sub_00000001401DDD50(int nValue);   // 0x00000001401DDD50

extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Initializer_0000000140157BA0
{
    Initializer_0000000140157BA0()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

// 0x0000000140157BA0
void sub_0000000140157BA0()
{
    static Initializer_0000000140157BA0 s_tInit;
    if (*(int*)g_0000000141F8A0E0 == 0 && g_0000000141EF6910 && g_0000000141EF6910->bD9)
        sub_00000001401DDD50(3);
}
