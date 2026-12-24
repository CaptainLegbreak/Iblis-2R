extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};

void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0

extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
extern bool g_0000000141DCF25F;   // 0x0000000141DCF25F
extern bool g_0000000141DEBB2C;   // 0x0000000141DEBB2C
extern bool g_0000000141DEBB2D;   // 0x0000000141DEBB2D

struct Initializer_000000014012C910
{
    Initializer_000000014012C910()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Registry;
struct SelectionWidget_1405EDCB0;
void sub_00000001405EDCB0(Registry* p, SelectionWidget_1405EDCB0* active, SelectionWidget_1405EDCB0* related);   // 0x00000001405EDCB0

struct PanelGroup_140605FC0
{
    char pad000[0x180];
    char tRegistry[0x8];                    // 0x180
    void* p188;                             // 0x188
    char pad190[8];
    void* pCurrent;                         // 0x198
};

struct UI
{
    char _unk0x00[0xD0];
    PanelGroup_140605FC0* group;            // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Child_140605FC0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Update();                  // 0x30
    char pad08[0x50 - 8];
    bool bActive;                           // 0x50
};

struct Screen_140605FC0;
SelectionWidget_1405EDCB0* sub_00000001405FEBE0(Screen_140605FC0* pScreen);   // 0x00000001405FEBE0

struct Screen_140605FC0
{
    char pad000[0x58];
    Child_140605FC0** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
    char pad068[0x160 - 0x68];
    SelectionWidget_1405EDCB0* pFocus;      // 0x160
    char pad168[8];
    void* p170;                             // 0x170
    bool b178;                              // 0x178

    void sub_0000000140605FC0();
};

// Per-frame update: counts the frame, takes the pending flag, makes itself the group's current screen (picking a
// focus the first time) and updates its active children.
// 0x0000000140605FC0
void Screen_140605FC0::sub_0000000140605FC0()
{
    static Initializer_000000014012C910 s_tInit;
    ++*(int*)g_0000000141E9ACD0;
    if (g_0000000141DCF25F)
    {
        bool bPending = g_0000000141DEBB2D;
        b178 = bPending;
        if (bPending)
        {
            g_0000000141DEBB2D = false;
            g_0000000141DEBB2C = false;
        }
    }
    UI* pUI = g_0000000141E076A8;
    void* p = pUI->group->p188;
    SelectionWidget_1405EDCB0* pOldFocus = pFocus;
    p170 = p;
    PanelGroup_140605FC0* pGroup = pUI->group;
    if (!pOldFocus)
    {
        pFocus = sub_00000001405FEBE0(this);
        sub_00000001405EDCB0((Registry*)pGroup->tRegistry, (SelectionWidget_1405EDCB0*)this, pFocus);
    }
    pGroup->pCurrent = this;
    for (Child_140605FC0** pp = ppChildren, **ppEnd = ppChildren + nChildren; pp != ppEnd; ++pp)
    {
        if ((*pp)->bActive)
            (*pp)->Update();
    }
}
