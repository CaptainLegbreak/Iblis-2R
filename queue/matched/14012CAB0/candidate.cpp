extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};

struct UI
{
    unsigned char reserved[0xD9];
    bool bD9;   // 0xD9
};

void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
void sub_000000014019B310(int nValue);   // 0x000000014019B310

extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Initializer_000000014012CAB0
{
    Initializer_000000014012CAB0()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

// 0x000000014012CAB0
void sub_000000014012CAB0()
{
    static Initializer_000000014012CAB0 s_tInit;
    if (*(int*)g_0000000141E9ACD0 == 0 && g_0000000141E076A8 && g_0000000141E076A8->bD9)
        sub_000000014019B310(3);
}
