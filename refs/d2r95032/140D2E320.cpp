struct Widget
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual Widget* GetFirstChild();    // 0x58
    void* _unk08;                       // 0x08
    Widget* pNext;                      // 0x10
    char _unk18[0xdac];                 // 0x18
    int nSelectedTab;                   // 0xdc4
};

Widget* UI_FindDescendantByName(Widget*, const char*);   // 0x0000000140667600
Widget* sub_0000000140668440();   // 0x0000000140668440
// iblis: differs the tree declares it void(), but here its result (the focused widget) is compared against the children
void sub_000000014066A700(Widget* pWidget, int nTab, int nFlags);   // 0x000000014066A700
struct Lobby_140D2E040;
void sub_0000000140D2E040(Lobby_140D2E040* pLobby);   // 0x0000000140D2E040

// 0x0000000140D2E320
void sub_0000000140D2E320(Widget* pPanel, int nTab)
{
    Widget* pTabs = UI_FindDescendantByName(pPanel, "LobbyTabs");
    if (!pTabs)
        return;
    Widget* pFocused = sub_0000000140668440();
    for (Widget* pChild = pTabs->GetFirstChild(); pChild; pChild = pChild->pNext)
    {
        if (pChild == pFocused)
        {
            if (pTabs->nSelectedTab != nTab)
            {
                sub_000000014066A700(pTabs, nTab, 0);
                sub_0000000140D2E040((Lobby_140D2E040*)pPanel);
            }
            return;
        }
    }
}
