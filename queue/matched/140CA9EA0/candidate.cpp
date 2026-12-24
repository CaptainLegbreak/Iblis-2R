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

Widget* UI_FindDescendantByName(Widget*, const char*);   // 0x00000001405F7CC0
Widget* sub_00000001405F8B00();   // 0x00000001405F8B00
// iblis: differs the tree declares it void(), but here its result (the focused widget) is compared against the children
void sub_00000001405FADC0(Widget* pWidget, int nTab, int nFlags);   // 0x00000001405FADC0
void sub_0000000140CA89E0(Widget* pPanel);   // 0x0000000140CA89E0

// 0x0000000140CA9EA0
void sub_0000000140CA9EA0(Widget* pPanel, int nTab)
{
    Widget* pTabs = UI_FindDescendantByName(pPanel, "LobbyTabs");
    if (!pTabs)
        return;
    Widget* pFocused = sub_00000001405F8B00();
    for (Widget* pChild = pTabs->GetFirstChild(); pChild; pChild = pChild->pNext)
    {
        if (pChild == pFocused)
        {
            if (pTabs->nSelectedTab != nTab)
            {
                sub_00000001405FADC0(pTabs, nTab, 0);
                sub_0000000140CA89E0(pPanel);
            }
            return;
        }
    }
}
