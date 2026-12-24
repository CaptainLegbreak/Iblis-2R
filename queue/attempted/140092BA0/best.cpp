// Applies the two "enabled" flags: with both off it refreshes panel 12 and clears the saved flag and the state; with
// either on it opens panel 12 (or, when the option record is in use, stores whether the interface asks for it).
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct State_14012DB00
{
    bool b00;                                   // 0x00
    bool bActive;                               // 0x01
};

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};

struct UI
{
    unsigned char reserved[0xD9];
    bool bD9;   // 0xD9
};

struct Registry_1400BD800
{
    char pad_0000[0x1334];
    bool b1334;   // 0x1334
    void SetFlag(bool b) { b1334 = b; }
};

struct Entry_0000000141D22FE1
{
    bool bOpen;   // 0x00
    char pad_01[0x0F];
};

void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
void sub_00000001400909B0(int, int);   // 0x00000001400909B0
void sub_0000000140090750(int, int);   // 0x0000000140090750
void sub_00000001400E98D0(int nSlot);   // 0x00000001400E98D0

extern State_14012DB00* g_00000001418FC7B8;   // 0x00000001418FC7B8
extern bool g_0000000141DCF25F;   // 0x0000000141DCF25F
extern int g_0000000141DD2380;   // 0x0000000141DD2380
extern unsigned int g_0000000141DD2314;   // 0x0000000141DD2314
extern Entry_0000000141D22FE1 g_0000000141D22FE1[];   // 0x0000000141D22FE1
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Initializer_000000014012C910
{
    Initializer_000000014012C910()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

inline bool IsWanted()
{
    static Initializer_000000014012C910 s_tInit;
    if (*(int*)g_0000000141E9ACD0 == 0 && g_0000000141E076A8 && g_0000000141E076A8->bD9)
        return true;
    return false;
}

inline bool IsWanted2()
{
    static Initializer_000000014012C910 s_tInit;
    return *(int*)g_0000000141E9ACD0 == 0 && g_0000000141E076A8 && g_0000000141E076A8->bD9;
}
inline int IsWanted4()
{
    static Initializer_000000014012C910 s_tInit;
    return *(int*)g_0000000141E9ACD0 == 0 && g_0000000141E076A8 && g_0000000141E076A8->bD9;
}
inline char IsWanted5()
{
    static Initializer_000000014012C910 s_tInit;
    if (*(int*)g_0000000141E9ACD0 == 0 && g_0000000141E076A8 && g_0000000141E076A8->bD9) return 1; return 0;
}
inline bool Set3(Registry_1400BD800* pRegistry, bool bWanted) { g_0000000141DD2380 = 1; return pRegistry->b1334 = bWanted; }
inline void Set5(Registry_1400BD800* pRegistry, bool b) { pRegistry->b1334 = b; g_0000000141DD2380 = 1; }
inline void Set6(Registry_1400BD800& t, int n) { t.b1334 = IsWanted2(); g_0000000141DD2380 = n; }
inline void Set7(Registry_1400BD800& t, int n) { t.b1334 = IsWanted(); g_0000000141DD2380 = n; }
inline void SetWanted2(Registry_1400BD800* pRegistry, const bool& bWanted)
{
    g_0000000141DD2380 = 1;
    pRegistry->b1334 = bWanted;
}
inline void SetWanted(Registry_1400BD800* pRegistry, bool bWanted)
{
    g_0000000141DD2380 = 1;
    pRegistry->b1334 = bWanted;
}

// 0x0000000140092BA0
void sub_0000000140092BA0()
{
    if (!g_00000001418FC7B8->b00 && !g_00000001418FC7B8->bActive)
    {
        if (g_0000000141DCF25F)
        {
            Registry_1400BD800* pRegistry = sub_00000001400BD800();
            g_0000000141DD2380 = 0;
            pRegistry->b1334 = false;
        }
        else
        {
            sub_00000001400909B0(12, 0);
            g_0000000141D22FE1[g_0000000141DD2314].bOpen = false;
            sub_00000001400E98D0(g_0000000141DD2314);
            g_0000000141DD2380 = 0;
        }
    }
    else if (g_0000000141DCF25F)
    {
        Registry_1400BD800* pRegistry = sub_00000001400BD800();
        static Initializer_000000014012C910 s_tInit;
        if (*(int*)g_0000000141E9ACD0 == 0 && g_0000000141E076A8 && g_0000000141E076A8->bD9) { pRegistry->b1334 = true; g_0000000141DD2380 = 1; return; } pRegistry->b1334 = false; g_0000000141DD2380 = 1; return;
    }
    else
    {
        sub_0000000140090750(12, 0);
        g_0000000141DD2380 = 1;
    }
}
