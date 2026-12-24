struct WidgetType;
WidgetType* sub_00000001405FE8A0();   // 0x00000001405FE8A0

struct Type_1406107B0
{
    char aUnknown00[0x10];
    Type_1406107B0* pBase;                  // 0x10
};

struct Cell_1406107B0
{
    int nColumn;
    int nRow;
};

struct Widget_1406107B0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10();
    virtual Type_1406107B0* GetType();              // 0x58
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18();
    virtual bool Select(Cell_1406107B0 tCell);      // 0x98

    char aUnknown08[0x30 - 0x08];
    Widget_1406107B0* pParent;              // 0x30
    char aUnknown38[0x50 - 0x38];
    bool bEnabled;                          // 0x50
    char aUnknown51[0x544 - 0x51];
    Cell_1406107B0 tSelected;               // 0x544
};

struct List_1406107B0
{
    char aUnknown00[0x58];
    Widget_1406107B0** pData;               // 0x58
    unsigned long long nSize;               // 0x60

    Widget_1406107B0* Get(int nIndex) const { return At(nIndex); }
    Widget_1406107B0* At(int nIndex) const { if (nIndex >= 0 && (unsigned int)nIndex < nSize) return pData[nIndex]; return nullptr; }
};

struct Selections_1406107B0
{
    char aUnknown00[0x338];
    char aBefore[0x30];                     // 0x338
    char aAfter[0x30];                      // 0x368
};

struct View_140643740
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Activate(Widget_1406107B0* pWidget);   // 0x80

    char aUnknown08[0x30 - 0x08];
    Widget_1406107B0* pParent;              // 0x30
    char aUnknown38[0xD0 - 0x38];
    Selections_1406107B0* pSelections;      // 0xD0
    List_1406107B0* pTabs;                  // 0xD8
    char aUnknownE0[0x102 - 0xE0];
    bool bAllEnabled;                       // 0x102
};

struct Owner_140643740
{
    char aUnknown00[0x55C];
    int nId;                                // 0x55C
};
Owner_140643740* sub_0000000140610730(View_140643740* pView);   // 0x0000000140610730

struct PanelGroup
{
    char aUnknown00[0x188];
    Widget_1406107B0* pFocused;             // 0x188
};
void sub_00000001405ED9A0(PanelGroup* pGroup, void* pWidget); // 0x00000001405ED9A0

struct UI
{
    char pad00[0xD0];
    PanelGroup* group;                      // 0xD0
};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern char g_0000000141DCF25F; // 0x0000000141DCF25F

inline bool IsPanel_1406107B0(Widget_1406107B0* pWidget)
{
    if (!pWidget)
        return false;
    Type_1406107B0* pPanel = (Type_1406107B0*)sub_00000001405FE8A0();
    for (Type_1406107B0* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pPanel)
            return true;
    }
    return false;
}

inline int LastEnabled_1406107B0(View_140643740* pView)
{
    struct W_pTabs_1 { List_1406107B0* v; }; W_pTabs_1 w_pTabs; w_pTabs.v = pView->pTabs; List_1406107B0*& pTabs = w_pTabs.v;
    unsigned int nCount = (unsigned int)pTabs->nSize;
    if (pView->bAllEnabled)
        return nCount - 1;
    int nLast = -1;
    for (int i = 0; i < (int)nCount; ++i)
    {
        Widget_1406107B0* pTab = pTabs->At(i);
        if (pTab && pTab->bEnabled)
            nLast = i;
    }
    return nLast;
}

// Moves the view's active tab by nDelta. Past either end the focus goes to the neighbour set for that side.
// 0x00000001406107B0
void sub_00000001406107B0(View_140643740* pView, int nDelta)
{
    Owner_140643740* pOwner = sub_0000000140610730(pView);
    if (!pOwner)
        return;
    int nTab = pOwner->nId + nDelta;
    if (nTab < 0)
    {
        sub_00000001405ED9A0(g_0000000141E076A8->group, pView->pSelections->aBefore);
        return;
    }
    if (nTab > LastEnabled_1406107B0(pView))
    {
        sub_00000001405ED9A0(g_0000000141E076A8->group, pView->pSelections->aAfter);
        return;
    }
    Widget_1406107B0* pTab = pView->pTabs->Get(nTab);
    if (g_0000000141DCF25F)
    {
        Widget_1406107B0* pPanel = pView->pParent;
        while (!IsPanel_1406107B0(pPanel))
            pPanel = pPanel->pParent;
        if (g_0000000141E076A8->group->pFocused == pPanel)
            pTab->Select(pTab->tSelected);
    }
    Widget_1406107B0* pNew = pView->pTabs->Get(nTab);
    if (pNew)
        pView->Activate(pNew);
}
