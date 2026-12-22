extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};

struct IObject_14065D120;
struct Owner_14065D120;
void sub_000000014065D120(Owner_14065D120* pThis, IObject_14065D120* pObject);   // 0x000000014065D120

struct UI
{
    unsigned char reserved[0xD0];
    Owner_14065D120* group;   // 0xD0
};

void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
void sub_0000000140089CE0(int nId, bool (*pfnCallback)());   // 0x0000000140089CE0
void sub_0000000140083290();   // 0x0000000140083290
struct Registry_1400D4F90;
Registry_1400D4F90* sub_00000001400D4F90();   // 0x00000001400D4F90

// One registration: an id and its handler.
struct Handler_140CB6570
{
    int nId;
    bool (*pfnCallback)();
};

extern Handler_140CB6570 g_00000001419D4300[7];   // 0x00000001419D4300
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern unsigned char g_0000000141D6826D;   // 0x0000000141D6826D

struct Initializer_0000000140CB6570
{
    Initializer_0000000140CB6570()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct Child_140CB6570
{
    virtual void Vf0(); virtual void Vf1(); virtual void Vf2(); virtual void Vf3();
    virtual void Vf4(); virtual void Vf5(); virtual void Vf6();
    virtual void Vf7();   // 0x38
    char pad08[0x48];
    bool b50;               // 0x50
};

struct Screen_140CB6570
{
    char pad00[0x58];
    Child_140CB6570** pChildren;            // 0x58
    unsigned long long nChildren;           // 0x60
};

// Screen opening: registers its seven handlers, refreshes the shared state, hands the screen to the
// UI owner when in game, drops one reference on the shared slots, then calls slot 7 of each enabled child.
// 0x0000000140CB6570
void sub_0000000140CB6570(Screen_140CB6570* pScreen)
{
    Handler_140CB6570* pHandler = g_00000001419D4300;
    for (int i = 0; i < 7; ++i, ++pHandler)
        sub_0000000140089CE0(pHandler->nId, pHandler->pfnCallback);
    sub_0000000140083290();
    sub_00000001400D4F90();
    if (g_0000000141EBE4B7)
        sub_000000014065D120(g_0000000141EF6910->group, (IObject_14065D120*)pScreen);

    static Initializer_0000000140CB6570 s_tInit;
    --*(int*)g_0000000141F8A0E0;

    Child_140CB6570** pBegin = pScreen->pChildren;
    Child_140CB6570** pEnd = pBegin + pScreen->nChildren;
    g_0000000141D6826D = 1;
    for (Child_140CB6570** p = pBegin; p != pEnd; ++p)
    {
        if ((*p)->b50)
            (*p)->Vf7();
    }
}
