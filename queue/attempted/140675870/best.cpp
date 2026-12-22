extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};

void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60

extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
extern bool g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern bool g_0000000141EDADCC;   // 0x0000000141EDADCC
extern bool g_0000000141EDADCD;   // 0x0000000141EDADCD

struct Initializer_0000000140157A00
{
    Initializer_0000000140157A00()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct Registry;
struct SelectionWidget_14065D670;
void sub_000000014065D670(Registry* p, SelectionWidget_14065D670* active, SelectionWidget_14065D670* related);   // 0x000000014065D670

struct PanelGroup_140675870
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
    PanelGroup_140675870* group;            // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Child_140675870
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

struct Screen_140675870;
SelectionWidget_14065D670* sub_000000014066E520(Screen_140675870* pScreen);   // 0x000000014066E520

struct Screen_140675870
{
    char pad000[0x58];
    Child_140675870** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
    char pad068[0x160 - 0x68];
    SelectionWidget_14065D670* pFocus;      // 0x160
    char pad168[8];
    void* p170;                             // 0x170
    bool b178;                              // 0x178

    void sub_0000000140675870();
};

// Per-frame update: counts the frame, takes the pending flag, makes itself the group's current screen (picking a
// focus the first time) and updates its active children.
// 0x0000000140675870
void Screen_140675870::sub_0000000140675870()
{
    static Initializer_0000000140157A00 s_tInit;
    ++*(int*)g_0000000141F8A0E0;
    if (g_0000000141EBE4B7)
    {
        bool bPending = g_0000000141EDADCD;
        b178 = bPending;
        if (bPending)
        {
            g_0000000141EDADCD = false;
            g_0000000141EDADCC = false;
        }
    }
    UI* pUI = g_0000000141EF6910;
    void* p = pUI->group->p188;
    SelectionWidget_14065D670* pOldFocus = pFocus;
    p170 = p;
    PanelGroup_140675870* pGroup = pUI->group;
    if (!pOldFocus)
    {
        pFocus = sub_000000014066E520(this);
        sub_000000014065D670((Registry*)pGroup->tRegistry, (SelectionWidget_14065D670*)this, pFocus);
    }
    pGroup->pCurrent = this;
    for (Child_140675870** pp = ppChildren, **ppEnd = ppChildren + nChildren; pp != ppEnd; ++pp)
    {
        if ((*pp)->bActive)
            (*pp)->Update();
    }
}
