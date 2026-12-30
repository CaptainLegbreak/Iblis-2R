// iblis: differs the same object under the type this unit uses
// 0x1401666C0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_1401666C0 {
struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual WidgetType* type() = 0;
};
const char* sub_000000014008FF60(int); // 0x14008FF60
struct UI;
extern UI* g_0000000141E076A8; // 0x141E076A8
Widget* sub_0000000140620140(UI*, const char*); // 0x140620140
WidgetType* sub_000000014019C840(); // 0x14019C840


// 0x1401666C0
static __declspec(noinline) Widget* sub_00000001401666C0()
{
    if (!g_0000000141E076A8)
        return nullptr;
    Widget* child = sub_0000000140620140(g_0000000141E076A8, sub_000000014008FF60(1));
    if (!child)
        return nullptr;
    WidgetType* expected = sub_000000014019C840();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            return child;
    }
    return nullptr;
}
}

// 0x140133DC0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140133DC0 {
extern void* g_0000000141DEBBA0;   // 0x0000000141DEBBA0
// iblis: differs the same object, seen through the types this unit names


// 0x0000000140133DC0
static __declspec(noinline) void* sub_0000000140133DC0()
{
    return g_0000000141DEBBA0;
}
}
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* pParent;                    // 0x10
};
#pragma pack(push, 1)
struct GridSpot_1401DA6C0
{
    int nX;
    int nY;
};
struct UNIT;
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual WidgetType* GetType();          // +0x58
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18();
    virtual void Select(GridSpot_1401DA6C0 tSpot);   // +0x98
    char pad008[0x544 - 0x08];
    GridSpot_1401DA6C0 tSpot;                // 0x544
};
#pragma pack(pop)
struct PanelGroup
{
    char unk0x000[0x188];
    Widget* pFocus;                         // 0x188
};
struct UI
{
    char unk0x00[0xB8];
    bool pending;                           // 0x0B8
    char unk0xB9[0xD0 - 0xB9];
    PanelGroup* group;                      // 0x0D0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
__forceinline Widget* call_1401666C0(Widget* a0) { return (Widget*)callee_1401666C0::sub_00000001401666C0(); }
__forceinline void* call_140133DC0() { return (void*)callee_140133DC0::sub_0000000140133DC0(); }
int ITEMSIsA(UNIT* pItem, int nItemType);   // 0x000000014022CD00
Widget* sub_00000001405F7C10(Widget* pObject, const char* szName);   // 0x00000001405F7C10
// iblis: differs the panel lookup returns a widget, used as one here; its own unit names only the entry
WidgetType* sub_00000001406034D0();   // 0x00000001406034D0
void sub_000000014019EC50(Widget* pPanel, bool bSecond);   // 0x000000014019EC50
void sub_00000001406042F0(Widget* pWidget, int nButton);   // 0x00000001406042F0
// iblis: differs the button handler of the base class: takes the widget and the button at this call

inline Widget* UI_CastWidget(Widget* pWidget, WidgetType* (*pfnType)())
{
    if (pWidget)
    {
        WidgetType* pWanted = pfnType();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->pParent)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
    return nullptr;
}

// A button of the pad over the inventory while an item is on the cursor: put it down in the grid or in a slot.
// 0x00000001401DA6C0
void sub_00000001401DA6C0(Widget* pWidget, int nButton)
{
    Widget* pPanel = call_1401666C0(pWidget);
    // The cursor's item, kept as a handle.
    const unsigned long long hItem = (unsigned long long)call_140133DC0();
    const bool bAny = ITEMSIsA((UNIT*)hItem, 0x35) != 0;
    UNIT* pItem = (UNIT*)hItem;
    if (g_0000000141E076A8->group->pFocus == pPanel && pItem && !bAny)
    {
        if (nButton == 1)
        {
            Widget* pGrid = UI_CastWidget(sub_00000001405F7C10(pPanel, "grid"), sub_00000001406034D0);
            pGrid->Select(pGrid->tSpot);
            if (g_0000000141E076A8)
                g_0000000141E076A8->pending = true;
        }
        else if (nButton == 2 || nButton == 3)
            sub_000000014019EC50(pPanel, nButton == 2);
    }
    else
        sub_00000001406042F0(pWidget, nButton);
}
