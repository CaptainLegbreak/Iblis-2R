struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();                  // slot 2
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void SetVisible(bool bVisible); // slot 10
    virtual WidgetType* GetType();          // slot 11
    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    Widget** begin;                    // 0x58
    unsigned long long count;           // 0x60
};

struct Animation_1401E3670 : Widget
{
    char pad68[0x90 - 0x68];
    int nLastFrame;                         // 0x90
    char pad94[0x140 - 0x94];
    float fFrame;                           // 0x140
    char pad144[1];
    bool bPlaying;                          // 0x145
};

struct Control : Widget
{
    char pad68[0x57A - 0x68];
    bool inactive;                          // 0x57A
};

struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType* sub_00000001401DB810();   // 0x00000001401DB810
WidgetType* sub_000000014060C380();   // 0x000000014060C380
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
void sub_00000001401E47E0(Widget* root, bool enabled);   // 0x00000001401E47E0
void* sub_0000000140133DC0();   // 0x0000000140133DC0
void sub_00000001405FE710(Control* pControl);   // 0x00000001405FE710
void sub_00000001405FE7B0(Control* pControl);   // 0x00000001405FE7B0
struct Object_1401E3F80;
void sub_00000001401E3F80(Object_1401E3F80* pObject);   // 0x00000001401E3F80
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

// Finds the named child when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_1401E3670(Widget* pPanel, const char* szName)
{
    Widget* pChild = reinterpret_cast<Widget*>(sub_00000001405F7C10(reinterpret_cast<Object_00000001405F7C10*>(pPanel), szName));
    if (pChild)
    {
        WidgetType* pWanted = pfnType();
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pChild;
        }
    }
    return nullptr;
}

// Per-frame update of the cube's panel: hides the grid while the flourish plays its last part, takes the flourish away when it
// is over, lets the convert button work only when nothing stands in its way, then updates the active children.
// 0x00000001401E3670
void sub_00000001401E3670(Widget* pPanel)
{
    if (Widget* pGrid = FindTyped_1401E3670<sub_00000001401DB810>(pPanel, "grid"))
    {
        Animation_1401E3670* pFlourish = static_cast<Animation_1401E3670*>(FindTyped_1401E3670<sub_000000014060C380>(pPanel, "flourish"));
        if (pFlourish && pFlourish->bPlaying && pFlourish->nLastFrame < (int)pFlourish->fFrame)
            pGrid->SetVisible(false);
        else
            pGrid->SetVisible(true);
        if (pFlourish && pFlourish->visible && !pFlourish->bPlaying)
            sub_00000001401E47E0(pPanel, false);
    }
    if (Control* pConvert = static_cast<Control*>(FindTyped_1401E3670<sub_00000001405FC760>(pPanel, "convert")))
    {
        if (sub_0000000140133DC0())
        {
            pConvert->inactive = true;
            sub_00000001405FE710(pConvert);
        }
        else
        {
            pConvert->inactive = false;
            sub_00000001405FE7B0(pConvert);
        }
    }
    if (g_0000000141DCF25F)
        sub_00000001401E3F80(reinterpret_cast<Object_1401E3F80*>(pPanel));
    if (pPanel->active)
    {
        Widget** ppEnd = pPanel->begin + pPanel->count;
        for (Widget** ppChild = pPanel->begin; ppChild != ppEnd; ++ppChild)
        {
            if ((*ppChild)->active)
                (*ppChild)->Update();
        }
    }
}
