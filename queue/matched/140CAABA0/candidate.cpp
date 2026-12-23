// The party panel is built: finds its list and its three borders, hides those, and fills the list with its rows.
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
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667550
// iblis: differs the root and the found child are widgets here
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_000000014067EB70();   // 0x000000014067EB70
WidgetType* sub_000000014066BE80();   // 0x000000014066BE80
struct Panel_140CAABA0 : Widget
{
    char pad68[0x190 - 0x68];
    Widget* pList;                          // 0x190
    char tMenu[0x10];                       // 0x198
    Widget* aBorders[3];                    // 0x1A8
    char pad1C0[0x208 - 0x1C0];
    int nRows;                              // 0x208
};
void sub_0000000140CACA40(Panel_140CAABA0* pPanel);   // 0x0000000140CACA40
void sub_0000000140663BF0(void* pBuffer, void* pSource, void* pExtra);   // 0x0000000140663BF0
int sub_0000000140CB0180(char* szBuffer, const char* szFormat, ...);   // 0x0000000140CB0180
void sub_000000014067F9F0(void* pQueue);   // 0x000000014067F9F0

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_140CAABA0(Widget* pPanel, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pPanel, szName);
    if (pChild)
    {
        WidgetType* pWanted = reinterpret_cast<WidgetType*>(pfnType());
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pChild;
        }
    }
    return nullptr;
}

// 0x0000000140CAABA0
void sub_0000000140CAABA0(Panel_140CAABA0* pPanel)
{
    sub_0000000140CACA40(pPanel);
    pPanel->pList = FindTyped_140CAABA0<EnumType_000000014014D5A0, sub_000000014067EB70>(pPanel, "ListContainer");
    sub_0000000140663BF0(pPanel->tMenu, const_cast<char*>("Menu\\partybar"), nullptr);
    char szName[16] = {};
    for (int i = 0; i < 3; ++i)
    {
        sub_0000000140CB0180(szName, "PartyBorder%d", i);
        pPanel->aBorders[i] = FindTyped_140CAABA0<WidgetType, sub_000000014066BE80>(pPanel, szName);
        if (pPanel->aBorders[i])
        {
            pPanel->aBorders[i]->SetVisible(false);
            pPanel->aBorders[i]->SetEnabled(false);
        }
    }
    for (int i = 0; i < pPanel->nRows; ++i)
        sub_000000014067F9F0(pPanel->pList);
}
