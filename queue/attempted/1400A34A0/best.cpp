// Applies the two "enabled" flags: with both off it refreshes panel 12 and clears the saved flag and the state; with
// either on it opens panel 12 (or, when the option record is in use, stores whether the interface asks for it).
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct State_140158B10
{
    bool b00;                                   // 0x00
    bool bActive;                               // 0x01
};

struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};

struct UI
{
    unsigned char reserved[0xD9];
    bool bD9;   // 0xD9
};

struct Registry_1400D4F90
{
    char pad_0000[0x1334];
    bool b1334;   // 0x1334
    void SetFlag(bool b) { b1334 = b; }
};

struct Entry_0000000141E12221
{
    bool bOpen;   // 0x00
    char pad_01[0x0F];
};

void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
Registry_1400D4F90* sub_00000001400D4F90();   // 0x00000001400D4F90
void sub_00000001400A1070(int, int);   // 0x00000001400A1070
void sub_00000001400A0E00(int, int);   // 0x00000001400A0E00
void sub_00000001401073B0(int nSlot);   // 0x00000001401073B0

extern State_140158B10* g_00000001419EB828;   // 0x00000001419EB828
extern bool g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern int g_0000000141EC1658;   // 0x0000000141EC1658
extern unsigned int g_0000000141EBE5EC;   // 0x0000000141EBE5EC
extern Entry_0000000141E12221 g_0000000141E12221[];   // 0x0000000141E12221
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Initializer_0000000140157A00
{
    Initializer_0000000140157A00()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

inline bool IsWanted()
{
    static Initializer_0000000140157A00 s_tInit;
    if (*(int*)g_0000000141F8A0E0 == 0 && g_0000000141EF6910 && g_0000000141EF6910->bD9)
        return true;
    return false;
}

inline bool IsWanted2()
{
    static Initializer_0000000140157A00 s_tInit;
    return *(int*)g_0000000141F8A0E0 == 0 && g_0000000141EF6910 && g_0000000141EF6910->bD9;
}
inline int IsWanted4()
{
    static Initializer_0000000140157A00 s_tInit;
    return *(int*)g_0000000141F8A0E0 == 0 && g_0000000141EF6910 && g_0000000141EF6910->bD9;
}
inline char IsWanted5()
{
    static Initializer_0000000140157A00 s_tInit;
    if (*(int*)g_0000000141F8A0E0 == 0 && g_0000000141EF6910 && g_0000000141EF6910->bD9) return 1; return 0;
}
inline bool Set3(Registry_1400D4F90* pRegistry, bool bWanted) { g_0000000141EC1658 = 1; return pRegistry->b1334 = bWanted; }
inline void Set5(Registry_1400D4F90* pRegistry, bool b) { pRegistry->b1334 = b; g_0000000141EC1658 = 1; }
inline void Set6(Registry_1400D4F90& t, int n) { t.b1334 = IsWanted2(); g_0000000141EC1658 = n; }
inline void Set7(Registry_1400D4F90& t, int n) { t.b1334 = IsWanted(); g_0000000141EC1658 = n; }
inline void SetWanted2(Registry_1400D4F90* pRegistry, const bool& bWanted)
{
    g_0000000141EC1658 = 1;
    pRegistry->b1334 = bWanted;
}
inline void SetWanted(Registry_1400D4F90* pRegistry, bool bWanted)
{
    g_0000000141EC1658 = 1;
    pRegistry->b1334 = bWanted;
}

// 0x00000001400A34A0
void sub_00000001400A34A0()
{
    if (!g_00000001419EB828->b00 && !g_00000001419EB828->bActive)
    {
        if (g_0000000141EBE4B7)
        {
            Registry_1400D4F90* pRegistry = sub_00000001400D4F90();
            g_0000000141EC1658 = 0;
            pRegistry->b1334 = false;
        }
        else
        {
            sub_00000001400A1070(12, 0);
            g_0000000141E12221[g_0000000141EBE5EC].bOpen = false;
            sub_00000001401073B0(g_0000000141EBE5EC);
            g_0000000141EC1658 = 0;
        }
    }
    else if (g_0000000141EBE4B7)
    {
        Registry_1400D4F90* pRegistry = sub_00000001400D4F90();
        static Initializer_0000000140157A00 s_tInit;
        if (*(int*)g_0000000141F8A0E0 == 0 && g_0000000141EF6910 && g_0000000141EF6910->bD9) { pRegistry->b1334 = true; g_0000000141EC1658 = 1; return; } pRegistry->b1334 = false; g_0000000141EC1658 = 1; return;
    }
    else
    {
        sub_00000001400A0E00(12, 0);
        g_0000000141EC1658 = 1;
    }
}
