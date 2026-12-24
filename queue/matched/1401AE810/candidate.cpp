extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};

void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0

struct SelectionWidget_1405EDCB0;
struct Registry
{
    bool bEnabled;
    SelectionWidget_1405EDCB0* current;
    SelectionWidget_1405EDCB0* handle;
};
void sub_00000001405EDCB0(Registry* p, SelectionWidget_1405EDCB0* active, SelectionWidget_1405EDCB0* related);   // 0x00000001405EDCB0

struct Screen_1401AE810
{
    char pad000[0x180];
    Registry tSelection;                    // 0x180
};
struct UI
{
    char pad00[0xD0];
    Screen_1401AE810* group;                // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

void sub_0000000140130EC0(int nMode, bool bFlag);   // 0x0000000140130EC0

struct Child_1401AE810
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void SetActive(bool bActive);   // 0x48
    virtual void SetShown(bool bShown);     // 0x50
    char pad08[0x50 - 0x08];
    bool bShown;                            // 0x50
    bool bActive;                           // 0x51
};

struct Initializer_00000001401AE810
{
    Initializer_00000001401AE810()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Panel_1401AE810
{
    char pad000[0x168];
    Child_1401AE810* pSelected;             // 0x168
    SelectionWidget_1405EDCB0* pHovered;    // 0x170
};

// Releases the selected child when it is active and shown: deactivates and hides it, restores the input mode, drops the
// shared count, and clears the hovered widget (out of the screen's selection first when it is the related one there).
// 0x00000001401AE810
void sub_00000001401AE810(Panel_1401AE810* pThis)
{
    Child_1401AE810* pSelected = pThis->pSelected;
    if (!pSelected || !pSelected->bActive || !pSelected->bShown)
        return;
    pSelected->SetActive(false);
    pThis->pSelected->SetShown(false);
    sub_0000000140130EC0(1, true);
    static Initializer_00000001401AE810 s_tInit;
    --*(int*)g_0000000141E9ACD0;
    if (pThis->pHovered)
    {
        Screen_1401AE810* pScreen = g_0000000141E076A8->group;
        if (pScreen->tSelection.handle == pThis->pHovered)
            sub_00000001405EDCB0(&pScreen->tSelection, pScreen->tSelection.current, nullptr);
        pThis->pHovered = nullptr;
    }
}
