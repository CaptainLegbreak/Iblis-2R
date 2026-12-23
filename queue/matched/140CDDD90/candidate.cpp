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
struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs this caller compares the returned type pointer with each ancestor of the widget's type; the void declarations ignore the return value
WidgetType* sub_000000014067BD20();   // 0x000000014067BD20
// iblis: differs this caller compares the returned type pointer with each ancestor of the widget's type

void sub_0000000140663BF0(void* pTimer, void* pValue, void* pExtra);   // 0x0000000140663BF0
struct Control;
void sub_000000014066E050(Control* pObject);   // 0x000000014066E050
struct Object;
void sub_000000014066CD70(Object* pObject);   // 0x000000014066CD70
static char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct Panel_140CDDD90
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

inline Widget* Cast_140CDDD90(void* pFound, WidgetType* (*pfnType)())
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

// 0x0000000140CDDD90
void sub_0000000140CDDD90(Panel_140CDDD90* pPanel)
{
    D2Object140D33A80Strc* pObject = (D2Object140D33A80Strc*)pPanel;
    if (pPanel->pAC8)
        sub_0000000140663BF0(pPanel->tC40, pPanel->pAC0, 0);
    pPanel->pLabel = Cast_140CDDD90(((void*)UI_FindDescendantByName((Object_0000000140667550*)pObject, "Label")), sub_0000000140675C90);
    if (g_0000000141EBE4B7)
    {
        pPanel->b459 = false;
        pPanel->b57A = true;
        sub_000000014066E050((Control*)pPanel);
    }
    Widget* pPulse = Cast_140CDDD90(((void*)UI_FindDescendantByName((Object_0000000140667550*)pObject, "Pulse")), sub_000000014067BD20);
    if (pPulse)
    {
        pPanel->pPulse = pPulse;
        pPulse->SetA(0);
        pPanel->pPulse->SetB(0);
    }
    sub_000000014066CD70((Object*)pPanel);
}
