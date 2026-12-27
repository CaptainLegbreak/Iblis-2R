#include <atomic>
struct Node_1405EC450 { char pad[0x30]; Node_1405EC450* pParent; char pad38[0x19]; bool bVisible; };
// The verified body: the compiler sees which registers it leaves alone.
// 0x00000001405EC450
static __declspec(noinline) bool sub_00000001405EC450(Node_1405EC450* pNode)
{
    if (!pNode->bVisible)
        return false;
    if (pNode->pParent && !sub_00000001405EC450(pNode->pParent))
        return false;
    return true;
}
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern bool g_0000000141DEBB2C;   // 0x0000000141DEBB2C
extern bool g_0000000141DEBB2D;   // 0x0000000141DEBB2D
extern bool g_0000000141DEBB2F;   // 0x0000000141DEBB2F
extern std::atomic<bool> g_0000000141D39C9A;   // 0x0000000141D39C9A
// iblis: differs an atomic flag, read here with a relaxed load
__forceinline bool sub_000000014015F0C0()
{
    return !g_0000000141DCF25F ? (g_0000000141DEBB2C || g_0000000141DEBB2D) && !g_0000000141DEBB2F && !g_0000000141D39C9A.load(std::memory_order_relaxed)
                               : g_0000000141DEBB2D && !g_0000000141DEBB2F;
}
struct Widget;
struct Widget_1405FEBE0;
struct Screen_1405FEBE0;
Widget_1405FEBE0* sub_00000001405FEBE0(Screen_1405FEBE0* pThis);   // 0x00000001405FEBE0
struct Registry;
struct SelectionWidget_1405EDCB0;
void sub_00000001405EDCB0(Registry* p, SelectionWidget_1405EDCB0* active, SelectionWidget_1405EDCB0* related);   // 0x00000001405EDCB0

struct Widget_1405ECA50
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
    Widget_1405ECA50* pParent;              // 0x30
    char pad38[0x50 - 0x38];
    bool bEnabled;                          // 0x50
    bool bVisible;                          // 0x51
    char pad52[0x58 - 0x52];
    Widget_1405ECA50** ppChildren;          // 0x58
    unsigned long long nChildren;           // 0x60
    char pad68[0x160 - 0x68];
    Widget_1405ECA50* pFocus;               // 0x160

    bool IsVisible() const { return bVisible && (!pParent || sub_00000001405EC450((Node_1405EC450*)pParent)); }
};

// Which widget is active and which one belongs to it; the widgets hear of a change.
struct Selection_1405ECA50
{
    bool bNotify;                           // 0x00
    Widget_1405ECA50* pActive;              // 0x08
    Widget_1405ECA50* pRelated;             // 0x10

    __forceinline void Clear()
    {
        Widget_1405ECA50* const pOldActive = pActive;
        Widget_1405ECA50* const pOldRelated = pRelated;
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

struct Root_1405ECA50 : Widget_1405ECA50
{
    Selection_1405ECA50 tHover;             // 0x168
    Selection_1405ECA50 tFocus;             // 0x180
    Widget_1405ECA50* pFocusScreen;         // 0x198

    __forceinline void FocusScreen(Widget_1405ECA50* pScreen)
    {
        if (!pScreen)
            return;
        Widget_1405ECA50* pWidget = pScreen->pFocus;
        if (!pWidget)
            pWidget = (Widget_1405ECA50*)sub_00000001405FEBE0((Screen_1405FEBE0*)pScreen);
        pScreen->pFocus = pWidget;
        sub_00000001405EDCB0((Registry*)&tFocus, (SelectionWidget_1405EDCB0*)pScreen, (SelectionWidget_1405EDCB0*)pWidget);
        pFocusScreen = pScreen;
    }
    void sub_00000001405ECA50();
};

// Drops the hovered widget and the focused one when they are no longer visible, then updates the children.
// 0x00000001405ECA50
void Root_1405ECA50::sub_00000001405ECA50()
{
    if (tHover.pRelated && (!tHover.pRelated->IsVisible() || !sub_000000014015F0C0()))
        tHover.Clear();
    Widget_1405ECA50* const pActive = tFocus.pActive;
    if (tFocus.pRelated && pActive && !tFocus.pRelated->IsVisible() && pActive->bVisible)
    {
        pActive->pFocus = nullptr;
        FocusScreen(tFocus.pActive);
    }
    if (bEnabled)
    {
        for (Widget_1405ECA50** pp = ppChildren, **ppEnd = pp + nChildren; pp != ppEnd; ++pp)
        {
            if ((*pp)->bEnabled)
                (*pp)->Update();
        }
    }
}
