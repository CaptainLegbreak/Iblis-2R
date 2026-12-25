extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct UI
{
    char pad000[0xB9];
    bool bEnabled;                       // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern bool g_0000000141DEBB2D;   // 0x0000000141DEBB2D
extern bool g_0000000141DEBB2C;   // 0x0000000141DEBB2C
struct Slot_00000001415222E0
{
    char aData[0x1C8];
};
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
struct Initializer_140C56F50
{
    Initializer_140C56F50()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};
struct Widget;
struct Object_140C48680;
void sub_0000000140C57330(Widget* pWidget, bool bOpen);   // 0x0000000140C57330
// iblis: differs this caller sets only the low byte of the second argument
void sub_0000000140C8EE70(Object_140C48680* pObject);   // 0x0000000140C8EE70
inline bool IsController_140C56F50()
{
    if (g_0000000141E076A8) return g_0000000141E076A8->bEnabled; return g_0000000141DEF328 > 0.0f;
}

// Opens the panel: without a controller both cursor flags are cleared; one more holds the shared slot.
// 0x0000000140C56F50
void sub_0000000140C56F50(Widget* pWidget)
{
    if (g_0000000141DCF25F && !IsController_140C56F50())
    {
        g_0000000141DEBB2D = false;
        g_0000000141DEBB2C = false;
    }
    static Initializer_140C56F50 s_tInit;
    ++*(int*)g_0000000141E9ACD0;
    sub_0000000140C57330(pWidget, true);
    sub_0000000140C8EE70(reinterpret_cast<Object_140C48680*>(pWidget));
}
