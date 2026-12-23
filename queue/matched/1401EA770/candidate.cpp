struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Widget
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08();
    virtual void SetActive(bool bActive);    // 0x48
    virtual void SetVisible(bool bVisible);  // 0x50
    virtual WidgetType* GetType();           // 0x58
};
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
inline Widget* FindChild(Widget* pRoot, const char* szName)
{
    return (Widget*)sub_0000000140667550((Object_0000000140667550*)pRoot, szName);
}
WidgetType* sub_000000014021EF60();   // 0x000000014021EF60
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
WidgetType* sub_000000014066BE80();   // 0x000000014066BE80
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
struct Unit;
Unit* sub_0000000140073B10(int nPlayer);   // 0x0000000140073B10
Unit* sub_000000014028A2A0(Unit* player);   // 0x000000014028A2A0

struct Panel_1401EA770
{
    char unk0x000[0x2A0];
    Widget* pRoot;                          // 0x2A0
};

// Returns the widget only when its type is, or derives from, the wanted one.
__forceinline Widget* AsGrid_1401EA770(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pWanted = sub_000000014021EF60();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return (Widget*)pWidget;
        }
    }
    return nullptr;
}
// Returns the widget only when its type is, or derives from, the wanted one.
__forceinline Widget* AsButton_1401EA770(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pWanted = sub_000000014066C0A0();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return (Widget*)pWidget;
        }
    }
    return nullptr;
}
// Returns the widget only when its type is, or derives from, the wanted one.
__forceinline Widget* AsImage_1401EA770(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pWanted = sub_000000014066BE80();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return (Widget*)pWidget;
        }
    }
    return nullptr;
}

// Shows the cube's grid and its button when the player has a cube, and the cover over them otherwise.
// 0x00000001401EA770
void sub_00000001401EA770(Panel_1401EA770* pPanel)
{
    if (!pPanel->pRoot)
        return;
    Widget* pGrid = AsGrid_1401EA770(FindChild(pPanel->pRoot, "horadriccube_grid"));
    Widget* pConvert = AsButton_1401EA770(FindChild(pPanel->pRoot, "convert"));
    Widget* pCover = AsImage_1401EA770(FindChild(pPanel->pRoot, "horadriccube_cover"));
    if (pGrid && pConvert && pCover)
    {
        Unit* pCube = sub_000000014028A2A0(sub_0000000140073B10(g_PlayerIndex));
        const bool bCube = pCube != nullptr;
        pGrid->SetActive(bCube);
        pGrid->SetVisible(bCube);
        pConvert->SetActive(bCube);
        pConvert->SetVisible(bCube);
        const bool bNoCube = pCube == nullptr;
        pCover->SetActive(bNoCube);
        pCover->SetVisible(bNoCube);
    }
}
