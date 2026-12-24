// iblis: std:c++17
#include <string.h>
// Whether the stash page takes a click: it stands on the panel, but not on the ladder toggle, the tabs or the close button,
// and the item on the cursor may lie there.
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Point
{
    int x;
    int y;
};
struct Widget
{
    virtual void Slot0();
    virtual void OnAttach();                // +0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7
    virtual bool Contains(Point tPoint);    // +0x40
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual bool TakesItems();              // +0x118

    char pad08[0x30 - 8];
    Widget* pParent;                        // 0x30
    char pad38[0x50 - 0x38];
    bool active;                            // 0x50
    bool visible;                           // 0x51
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_00000001405FE8A0();   // 0x00000001405FE8A0
struct Record_140227310
{
    int n0;                                 // 0x000
    unsigned int nId;                       // 0x004
    char pad008[0x1BD - 8];
    unsigned char nVersion;                 // 0x1BD
};
Record_140227310* sub_0000000140133DC0();   // 0x0000000140133DC0
struct Record_140214DE0
{
    char pad000[0x1BD];
    bool b1BD;                              // 0x1BD
};
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0
struct Input_1401B0830
{
    int n0;                                 // 0x00
    int x;                                  // 0x04
    int y;                                  // 0x08
};

// Whether a widget's type is, or derives from, the wanted one.
inline Widget* As_1401B0830(Widget* pWidget, WidgetType* pWanted)
{
    for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}

inline Widget* FindPanel_1401B0830(Widget* pWidget)
{
    Widget* pPanel = pWidget->pParent;
    while (!(pPanel && As_1401B0830(pPanel, reinterpret_cast<WidgetType*>(sub_00000001405FE8A0()))))
        pPanel = pPanel->pParent;
    return pPanel;
}
inline bool Contains_1401B0830(Widget* pWidget, const Input_1401B0830* pInput)
{
    return pWidget->Contains({pInput->x, pInput->y});
}

// 0x00000001401B0830
bool sub_00000001401B0830(Widget* pWidget, const Input_1401B0830* pInput)
{
    Widget* pPanel = FindPanel_1401B0830(pWidget);
    Widget* pTabs = UI_FindDescendantByName(FindPanel_1401B0830(pWidget), "BankTabs");
    Widget* pClose = UI_FindDescendantByName(FindPanel_1401B0830(pWidget), "close");
    Record_140227310* pItem = sub_0000000140133DC0();
    if (!pTabs || !pClose || !pItem || !pWidget->TakesItems())
        return false;
    if (!sub_0000000140214DE0(pItem->nVersion, pItem->nId)->b1BD)
        return false;
    Widget* pToggle = UI_FindDescendantByName(pPanel, "ShowPreviousLadderSeasonToggle");
    if (pToggle && pToggle->visible && pToggle->active && Contains_1401B0830(pToggle, pInput))
        return false;
    return Contains_1401B0830(pPanel, pInput) && !Contains_1401B0830(pTabs, pInput) && !Contains_1401B0830(pClose, pInput);
}
