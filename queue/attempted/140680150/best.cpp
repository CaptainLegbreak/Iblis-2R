struct WidgetType;
WidgetType* sub_000000014066E1E0();   // 0x000000014066E1E0

struct Type_140680150
{
    char aUnknown00[0x10];
    Type_140680150* pBase;                  // 0x10
};

struct Cell_140680150
{
    int nColumn;
    int nRow;
};

struct Widget_140680150
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10();
    virtual Type_140680150* GetType();              // 0x58
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18();
    virtual bool Select(Cell_140680150 tCell);      // 0x98

    char aUnknown08[0x30 - 0x08];
    Widget_140680150* pParent;              // 0x30
    char aUnknown38[0x50 - 0x38];
    bool bEnabled;                          // 0x50
    char aUnknown51[0x544 - 0x51];
    Cell_140680150 tSelected;               // 0x544
};

struct List_140680150
{
    char aUnknown00[0x58];
    Widget_140680150** pData;               // 0x58
    unsigned long long nSize;               // 0x60

    Widget_140680150* Get(int nIndex) const { return At(nIndex); }
    Widget_140680150* At(int nIndex) const { if (nIndex >= 0 && (unsigned int)nIndex < nSize) return pData[nIndex]; return nullptr; }
};

struct Selections_140680150
{
    char aUnknown00[0x338];
    char aBefore[0x30];                     // 0x338
    char aAfter[0x30];                      // 0x368
};

struct View_1406B2F30
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Activate(Widget_140680150* pWidget);   // 0x80

    char aUnknown08[0x30 - 0x08];
    Widget_140680150* pParent;              // 0x30
    char aUnknown38[0xD0 - 0x38];
    Selections_140680150* pSelections;      // 0xD0
    List_140680150* pTabs;                  // 0xD8
    char aUnknownE0[0x102 - 0xE0];
    bool bAllEnabled;                       // 0x102
};

struct Owner_1406B2F30
{
    char aUnknown00[0x55C];
    int nId;                                // 0x55C
};
Owner_1406B2F30* sub_00000001406800D0(View_1406B2F30* pView);   // 0x00000001406800D0

struct PanelGroup
{
    char aUnknown00[0x188];
    Widget_140680150* pFocused;             // 0x188
};
void sub_000000014065D360(PanelGroup* pGroup, void* pWidget); // 0x000000014065D360

struct UI
{
    char pad00[0xD0];
    PanelGroup* group;                      // 0xD0
};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern char g_0000000141EBE4B7; // 0x0000000141EBE4B7

inline bool IsPanel_140680150(Widget_140680150* pWidget)
{
    if (!pWidget)
        return false;
    Type_140680150* pPanel = (Type_140680150*)sub_000000014066E1E0();
    for (Type_140680150* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pPanel)
            return true;
    }
    return false;
}

inline int LastEnabled_140680150(View_1406B2F30* pView)
{
    struct W_pTabs_1 { List_140680150* v; }; W_pTabs_1 w_pTabs; w_pTabs.v = pView->pTabs; List_140680150*& pTabs = w_pTabs.v;
    unsigned int nCount = (unsigned int)pTabs->nSize;
    if (pView->bAllEnabled)
        return nCount - 1;
    int nLast = -1;
    for (int i = 0; i < (int)nCount; ++i)
    {
        Widget_140680150* pTab = pTabs->At(i);
        if (pTab && pTab->bEnabled)
            nLast = i;
    }
    return nLast;
}

// Moves the view's active tab by nDelta. Past either end the focus goes to the neighbour set for that side.
// 0x0000000140680150
void sub_0000000140680150(View_1406B2F30* pView, int nDelta)
{
    Owner_1406B2F30* pOwner = sub_00000001406800D0(pView);
    if (!pOwner)
        return;
    int nTab = pOwner->nId + nDelta;
    if (nTab < 0)
    {
        sub_000000014065D360(g_0000000141EF6910->group, pView->pSelections->aBefore);
        return;
    }
    if (nTab > LastEnabled_140680150(pView))
    {
        sub_000000014065D360(g_0000000141EF6910->group, pView->pSelections->aAfter);
        return;
    }
    Widget_140680150* pTab = pView->pTabs->Get(nTab);
    if (g_0000000141EBE4B7)
    {
        Widget_140680150* pPanel = pView->pParent;
        while (!IsPanel_140680150(pPanel))
            pPanel = pPanel->pParent;
        if (g_0000000141EF6910->group->pFocused == pPanel)
            pTab->Select(pTab->tSelected);
    }
    Widget_140680150* pNew = pView->pTabs->Get(nTab);
    if (pNew)
        pView->Activate(pNew);
}
