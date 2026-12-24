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
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000
inline bool IsFeatureEnabled(int nId) { return g_0000000141DDF000[nId]; }
struct Registry_1400BD800;
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
bool sub_00000001400BFB10(Registry_1400BD800* pRegistry, int nPlayer);   // 0x00000001400BFB10
struct Map_1400932B0;
unsigned char sub_00000001400932B0(const Map_1400932B0* pMap, unsigned long long nHash);   // 0x00000001400932B0
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
void sub_00000001401594D0(int nValue);   // 0x00000001401594D0

extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Initializer_000000014012D180
{
    Initializer_000000014012D180()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

// 0x000000014012D180
void sub_000000014012D180()
{
    static Initializer_000000014012D180 s_tInit;
    if (((*(int*)g_0000000141E9ACD0 == 0 && g_0000000141E076A8 && g_0000000141E076A8->bD9) || IsFeatureEnabled(1))
        && sub_00000001400BFB10(sub_00000001400BD800(), g_PlayerIndex))
        sub_00000001401594D0(sub_00000001400932B0(static_cast<const Map_1400932B0*>(g_0000000141E076B0), 0xF2D7CF8E9CC08212ull));
}
