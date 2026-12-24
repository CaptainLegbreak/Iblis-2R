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
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
inline Widget* FindChild(Widget* pRoot, const char* szName)
{
    return (Widget*)sub_00000001405F7C10((Object_00000001405F7C10*)pRoot, szName);
}
WidgetType* sub_00000001401DB810();   // 0x00000001401DB810
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
WidgetType* sub_00000001405FC540();   // 0x00000001405FC540
extern int g_PlayerIndex;   // 0x0000000141DD2314
struct Unit;
Unit* sub_000000014006B290(int nPlayer);   // 0x000000014006B290
Unit* sub_0000000140243190(Unit* player);   // 0x0000000140243190

struct Panel_1401A8280
{
    char unk0x000[0x2A0];
    Widget* pRoot;                          // 0x2A0
};

// Returns the widget only when its type is, or derives from, the wanted one.
__forceinline Widget* AsGrid_1401A8280(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pWanted = sub_00000001401DB810();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return (Widget*)pWidget;
        }
    }
    return nullptr;
}
// Returns the widget only when its type is, or derives from, the wanted one.
__forceinline Widget* AsButton_1401A8280(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pWanted = sub_00000001405FC760();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return (Widget*)pWidget;
        }
    }
    return nullptr;
}
// Returns the widget only when its type is, or derives from, the wanted one.
__forceinline Widget* AsImage_1401A8280(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pWanted = sub_00000001405FC540();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return (Widget*)pWidget;
        }
    }
    return nullptr;
}

// Shows the cube's grid and its button when the player has a cube, and the cover over them otherwise.
// 0x00000001401A8280
void sub_00000001401A8280(Panel_1401A8280* pPanel)
{
    if (!pPanel->pRoot)
        return;
    Widget* pGrid = AsGrid_1401A8280(FindChild(pPanel->pRoot, "horadriccube_grid"));
    Widget* pConvert = AsButton_1401A8280(FindChild(pPanel->pRoot, "convert"));
    Widget* pCover = AsImage_1401A8280(FindChild(pPanel->pRoot, "horadriccube_cover"));
    if (pGrid && pConvert && pCover)
    {
        Unit* pCube = sub_0000000140243190(sub_000000014006B290(g_PlayerIndex));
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
