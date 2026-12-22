extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};

void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0

struct SelectionWidget_14065D670;
struct Registry
{
    bool bEnabled;
    SelectionWidget_14065D670* current;
    SelectionWidget_14065D670* handle;
};
void sub_000000014065D670(Registry* p, SelectionWidget_14065D670* active, SelectionWidget_14065D670* related);   // 0x000000014065D670

struct Screen_1401F0F40
{
    char pad000[0x180];
    Registry tSelection;                    // 0x180
};
struct UI
{
    char pad00[0xD0];
    Screen_1401F0F40* group;                // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

void sub_000000014015BEE0(int nMode, bool bFlag);   // 0x000000014015BEE0

struct Child_1401F0F40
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

struct Initializer_00000001401F0F40
{
    Initializer_00000001401F0F40()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct Panel_1401F0F40
{
    char pad000[0x168];
    Child_1401F0F40* pSelected;             // 0x168
    SelectionWidget_14065D670* pHovered;    // 0x170
};

// Releases the selected child when it is active and shown: deactivates and hides it, restores the input mode, drops the
// shared count, and clears the hovered widget (out of the screen's selection first when it is the related one there).
// 0x00000001401F0F40
void sub_00000001401F0F40(Panel_1401F0F40* pThis)
{
    Child_1401F0F40* pSelected = pThis->pSelected;
    if (!pSelected || !pSelected->bActive || !pSelected->bShown)
        return;
    pSelected->SetActive(false);
    pThis->pSelected->SetShown(false);
    sub_000000014015BEE0(1, true);
    static Initializer_00000001401F0F40 s_tInit;
    --*(int*)g_0000000141F8A0E0;
    if (pThis->pHovered)
    {
        Screen_1401F0F40* pScreen = g_0000000141EF6910->group;
        if (pScreen->tSelection.handle == pThis->pHovered)
            sub_000000014065D670(&pScreen->tSelection, pScreen->tSelection.current, nullptr);
        pThis->pHovered = nullptr;
    }
}
