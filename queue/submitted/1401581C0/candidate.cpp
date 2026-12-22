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
bool sub_00000001400A03E0(int nValue);   // 0x00000001400A03E0
struct Registry_1400D4F90;
Registry_1400D4F90* sub_00000001400D4F90();   // 0x00000001400D4F90
bool sub_00000001400D7310(Registry_1400D4F90* pRegistry, int nPlayer);   // 0x00000001400D7310
struct Map_1400A3BB0;
unsigned char sub_00000001400A3BB0(const Map_1400A3BB0* pMap, unsigned long long nHash);   // 0x00000001400A3BB0
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
void sub_00000001401901E0(int nValue);   // 0x00000001401901E0

extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Initializer_00000001401581C0
{
    Initializer_00000001401581C0()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

// 0x00000001401581C0
void sub_00000001401581C0()
{
    static Initializer_00000001401581C0 s_tInit;
    if (((*(int*)g_0000000141F8A0E0 == 0 && g_0000000141EF6910 && g_0000000141EF6910->bD9) || sub_00000001400A03E0(1))
        && sub_00000001400D7310(sub_00000001400D4F90(), g_PlayerIndex))
        sub_00000001401901E0(sub_00000001400A3BB0(static_cast<const Map_1400A3BB0*>(g_0000000141EF6918), 0xF2D7CF8E9CC08212ull));
}
