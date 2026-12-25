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
Widget* sub_00000001401666C0(Widget* pWidget);   // 0x00000001401666C0
void* sub_0000000140133DC0();   // 0x0000000140133DC0
int IsA(void*,int);   // 0x000000014022CD00
Widget* sub_00000001405F7C10(Widget* pObject, const char* szName);   // 0x00000001405F7C10
// iblis: differs the same object under the type this unit uses
WidgetType* sub_00000001406034D0();   // 0x00000001406034D0
void sub_000000014019EC50(Widget* pPanel, bool bSecond);   // 0x000000014019EC50
void sub_00000001406042F0(Widget* pWidget, int nButton);   // 0x00000001406042F0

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

inline bool IsAnyCursor(void** pp) { *pp = sub_0000000140133DC0(); return IsA(*pp, 0x35) != 0; }
struct Cur { void* p; bool bAny; };
inline Cur GetCur() { Cur t; t.p = sub_0000000140133DC0(); t.bAny = IsA(t.p, 0x35) != 0; return t; }
struct Ref { void* p; Ref(void* q) : p(q) {} bool Any() const { return IsA(p, 0x35) != 0; } };
inline Ref GetR() { return Ref(sub_0000000140133DC0()); }
inline bool IsAnyR(Ref t) { return IsA(t.p, 0x35) != 0; }
inline bool IsAnyP(void* p) { return IsA(p, 0x35) != 0; }
inline void* Set(void*& a, void* b) { a = b; return b; }
struct UnitX { int n; };
// A button of the pad over the inventory while an item is on the cursor: put it down in the grid or in a slot.
// 0x00000001401DA6C0
void sub_00000001401DA6C0(Widget* pWidget, int nButton)
{
    Widget* pPanel = sub_00000001401666C0(pWidget);
    const unsigned long long nItem = (unsigned long long)sub_0000000140133DC0(); const bool bAny = IsA((void*)nItem, 0x35) != 0; void* pItem = (void*)nItem;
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
