struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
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
    virtual void Slot9(bool bValue);         // +0x48
    virtual void Slot10(bool bValue);        // +0x50
    virtual WidgetType* GetType();          // +0x58
};

struct Panel_1406C8C80 : Widget
{
    char unk0x08[0x88 - 0x08];
    Widget* pChannelName;                   // 0x88
    Widget* pListBackground;                // 0x90
    Widget* pChannelList;                   // 0x98
    Widget* pChannelDropDownButton;         // 0xA0
};

struct D2Object140D33A80Strc;
void* sub_0000000140667550(D2Object140D33A80Strc* pRoot, const char* szName);   // 0x0000000140667550
// iblis: differs the tree has this name on two functions, and this unit calls both
inline Widget* FindWidget(Widget* pRoot, const char* szName) { return (Widget*)sub_0000000140667550((D2Object140D33A80Strc*)pRoot, szName); }
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it

WidgetType* sub_000000014067EB70();   // 0x000000014067EB70
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_000000014067B4F0();   // 0x000000014067B4F0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it

// Finds the named descendant when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)(), Widget* (*pfnFind)(Widget*, const char*) = FindWidget>
inline Widget* FindTyped_1406C8C80(Panel_1406C8C80* pPanel, const char* szName)
{
    Widget* pChild = pfnFind(pPanel, szName);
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

// Looks up the chat channel widgets and hides the list's background.
// 0x00000001406C8C80
void sub_00000001406C8C80(Panel_1406C8C80* pPanel)
{
    pPanel->pChannelName = FindTyped_1406C8C80<sub_0000000140675C90>(pPanel, "ChannelName");
    pPanel->pListBackground = FindWidget(pPanel, "ListBackground");
    pPanel->pChannelList = FindTyped_1406C8C80<sub_000000014067EB70, UI_FindDescendantByName>(pPanel, "ChannelList");
    pPanel->pChannelDropDownButton = FindTyped_1406C8C80<sub_000000014067B4F0>(pPanel, "ChannelDropDownButton");
    if (pPanel->pListBackground)
    {
        pPanel->pListBackground->Slot9(false);
        pPanel->pListBackground->Slot10(false);
    }
}
