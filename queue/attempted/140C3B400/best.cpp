extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};

struct IObject_1405FED20;
struct Owner_1405FED20;
void sub_00000001405FED20(Owner_1405FED20* pThis, IObject_1405FED20* pObject);   // 0x00000001405FED20

struct UI
{
    unsigned char reserved[0xD0];
    Owner_1405FED20* group;   // 0xD0
};

void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
void sub_000000014007AB40(int nId, bool (*pfnCallback)());   // 0x000000014007AB40
void sub_0000000140076790();   // 0x0000000140076790
struct Registry_1400BD800;
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800

// One registration: an id and its handler.
struct Handler_140C3B400
{
    int nId;
    bool (*pfnCallback)();
};

extern Handler_140C3B400 g_00000001418E5320[7];   // 0x00000001418E5320
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern unsigned char g_0000000141C79061;   // 0x0000000141C79061

struct Initializer_0000000140C3B400
{
    Initializer_0000000140C3B400()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Child_140C3B400
{
    virtual void Vf0(); virtual void Vf1(); virtual void Vf2(); virtual void Vf3();
    virtual void Vf4(); virtual void Vf5(); virtual void Vf6();
    virtual void Vf7();   // 0x38
    char pad08[0x48];
    bool b50;               // 0x50
};

struct Screen_140C3B400
{
    char pad00[0x58];
    Child_140C3B400** pChildren;            // 0x58
    unsigned long long nChildren;           // 0x60
};

// Screen opening: registers its seven handlers, refreshes the shared state, hands the screen to the
// UI owner when in game, drops one reference on the shared slots, then calls slot 7 of each enabled child.
// 0x0000000140C3B400
void sub_0000000140C3B400(Screen_140C3B400* pScreen)
{
    Handler_140C3B400* pHandler = g_00000001418E5320;
    for (int i = 0; i < 7; ++i, ++pHandler)
        sub_000000014007AB40(pHandler->nId, pHandler->pfnCallback);
    sub_0000000140076790();
    sub_00000001400BD800();
    if (g_0000000141DCF25F)
        sub_00000001405FED20(g_0000000141E076A8->group, (IObject_1405FED20*)pScreen);

    static Initializer_0000000140C3B400 s_tInit;
    --*(int*)g_0000000141E9ACD0;

    Child_140C3B400** pBegin = pScreen->pChildren;
    Child_140C3B400** pEnd = pBegin + pScreen->nChildren;
    g_0000000141C79061 = 1;
    for (Child_140C3B400** p = pBegin; p != pEnd; ++p)
    {
        if ((*p)->b50)
            (*p)->Vf7();
    }
}
