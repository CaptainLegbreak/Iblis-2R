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
    virtual void SetA(int n) = 0;      // 0x48
    virtual void SetB(int n) = 0;      // 0x50
    virtual WidgetType* type() = 0;    // 0x58
};
struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
// iblis: differs this caller compares the returned type pointer with each ancestor of the widget's type; the void declarations ignore the return value
WidgetType* sub_000000014060C380();   // 0x000000014060C380
// iblis: differs this caller compares the returned type pointer with each ancestor of the widget's type

void sub_00000001405F42B0(void* pTimer, void* pValue, void* pExtra);   // 0x00000001405F42B0
struct Control;
void sub_00000001405FE710(Control* pObject);   // 0x00000001405FE710
struct Object;
void sub_00000001405FD430(Object* pObject);   // 0x00000001405FD430
static char g_0000000141DCF25F;   // 0x0000000141DCF25F

struct Panel_140C5D680
{
    char pad000[0x459];
    bool b459;                              // 0x459
    char pad45A[0x57A - 0x45A];
    bool b57A;                              // 0x57A
    char pad57B[0xAC0 - 0x57B];
    void* pAC0;                             // 0xAC0
    void* pAC8;                             // 0xAC8
    char padAD0[0xC40 - 0xAD0];
    char tC40[0x10];                        // 0xC40
    Widget* pLabel;                         // 0xC50
    char padC58[8];
    Widget* pPulse;                         // 0xC60
};

inline Widget* Cast_140C5D680(void* pFound, WidgetType* (*pfnType)())
{
    Widget* pWidget = (Widget*)pFound;
    if (pWidget)
    {
        WidgetType* pWanted = pfnType();
        for (WidgetType* pType = pWidget->type(); pType; pType = pType->parent)
            if (pType == pWanted)
                return pWidget;
    }
    return 0;
}

// 0x0000000140C5D680
void sub_0000000140C5D680(Panel_140C5D680* pPanel)
{
    D2Object140CB0CD0Strc* pObject = (D2Object140CB0CD0Strc*)pPanel;
    if (pPanel->pAC8)
        sub_00000001405F42B0(pPanel->tC40, pPanel->pAC0, 0);
    pPanel->pLabel = Cast_140C5D680(((void*)UI_FindDescendantByName((Object_00000001405F7C10*)pObject, "Label")), sub_00000001406063D0);
    if (g_0000000141DCF25F)
    {
        pPanel->b459 = false;
        pPanel->b57A = true;
        sub_00000001405FE710((Control*)pPanel);
    }
    Widget* pPulse = Cast_140C5D680(((void*)UI_FindDescendantByName((Object_00000001405F7C10*)pObject, "Pulse")), sub_000000014060C380);
    if (pPulse)
    {
        pPanel->pPulse = pPulse;
        pPulse->SetA(0);
        pPanel->pPulse->SetB(0);
    }
    sub_00000001405FD430((Object*)pPanel);
}
