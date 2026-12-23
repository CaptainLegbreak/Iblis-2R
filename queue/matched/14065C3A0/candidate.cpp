struct Node_14065BDA0 { char pad[0x30]; Node_14065BDA0* pParent; char pad38[0x19]; bool bVisible; };
// The verified body: the compiler sees which registers it leaves alone.
// 0x000000014065BDA0
static __declspec(noinline) bool sub_000000014065BDA0(Node_14065BDA0* pNode)
{
    if (!pNode->bVisible)
        return false;
    if (pNode->pParent && !sub_000000014065BDA0(pNode->pParent))
        return false;
    return true;
}
bool sub_000000014015F0C0();   // 0x000000014015F0C0
struct Widget;
struct Widget_14066E520;
struct Screen_14066E520;
Widget_14066E520* sub_000000014066E520(Screen_14066E520* pThis);   // 0x000000014066E520
struct Registry;
struct SelectionWidget_14065D670;
void sub_000000014065D670(Registry* p, SelectionWidget_14065D670* active, SelectionWidget_14065D670* related);   // 0x000000014065D670

struct Widget_14065C3A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();                  // 0x10
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void OnActivate();              // 0x60
    virtual void OnDeactivate();            // 0x68
    virtual void OnRelatedDeactivate();     // 0x70

    char pad08[0x30 - 0x08];
    Widget_14065C3A0* pParent;              // 0x30
    char pad38[0x50 - 0x38];
    bool bEnabled;                          // 0x50
    bool bVisible;                          // 0x51
    char pad52[0x58 - 0x52];
    Widget_14065C3A0** ppChildren;          // 0x58
    unsigned long long nChildren;           // 0x60
    char pad68[0x160 - 0x68];
    Widget_14065C3A0* pFocus;               // 0x160

    bool IsVisible() const { return bVisible && (!pParent || sub_000000014065BDA0((Node_14065BDA0*)pParent)); }
};

// Which widget is active and which one belongs to it; the widgets hear of a change.
struct Selection_14065C3A0
{
    bool bNotify;                           // 0x00
    Widget_14065C3A0* pActive;              // 0x08
    Widget_14065C3A0* pRelated;             // 0x10

    __forceinline void Clear()
    {
        Widget_14065C3A0* const pOldActive = pActive;
        Widget_14065C3A0* const pOldRelated = pRelated;
        if (bNotify)
        {
            pActive = nullptr;
            pRelated = nullptr;
            if (pOldRelated)
                pOldRelated->OnRelatedDeactivate();
            if (pOldActive)
                pOldActive->OnDeactivate();
        }
        pActive = nullptr;
        pRelated = nullptr;
    }
};

struct Root_14065C3A0 : Widget_14065C3A0
{
    Selection_14065C3A0 tHover;             // 0x168
    Selection_14065C3A0 tFocus;             // 0x180
    Widget_14065C3A0* pFocusScreen;         // 0x198

    __forceinline void FocusScreen(Widget_14065C3A0* pScreen)
    {
        if (!pScreen)
            return;
        Widget_14065C3A0* pWidget = pScreen->pFocus;
        if (!pWidget)
            pWidget = (Widget_14065C3A0*)sub_000000014066E520((Screen_14066E520*)pScreen);
        pScreen->pFocus = pWidget;
        sub_000000014065D670((Registry*)&tFocus, (SelectionWidget_14065D670*)pScreen, (SelectionWidget_14065D670*)pWidget);
        pFocusScreen = pScreen;
    }
    void sub_000000014065C3A0();
};

// Drops the hovered widget and the focused one when they are no longer visible, then updates the children.
// 0x000000014065C3A0
void Root_14065C3A0::sub_000000014065C3A0()
{
    if (tHover.pRelated && (!tHover.pRelated->IsVisible() || !sub_000000014015F0C0()))
        tHover.Clear();
    Widget_14065C3A0* const pActive = tFocus.pActive;
    if (tFocus.pRelated && pActive && !tFocus.pRelated->IsVisible() && pActive->bVisible)
    {
        pActive->pFocus = nullptr;
        FocusScreen(tFocus.pActive);
    }
    if (bEnabled)
    {
        for (Widget_14065C3A0** pp = ppChildren, **ppEnd = pp + nChildren; pp != ppEnd; ++pp)
        {
            if ((*pp)->bEnabled)
                (*pp)->Update();
        }
    }
}
