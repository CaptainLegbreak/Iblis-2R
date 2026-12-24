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
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7C10
// iblis: differs the root and the found child are widgets here
struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_000000014060F1E0();   // 0x000000014060F1E0
WidgetType* sub_00000001405FC540();   // 0x00000001405FC540
struct Panel_140C2EED0 : Widget
{
    char pad68[0x190 - 0x68];
    Widget* pList;                          // 0x190
    char tMenu[0x10];                       // 0x198
    Widget* aBorders[3];                    // 0x1A8
    char pad1C0[0x208 - 0x1C0];
    int nRows;                              // 0x208
};
void sub_0000000140C30990(Panel_140C2EED0* pPanel);   // 0x0000000140C30990
void sub_00000001405F42B0(void* pBuffer, void* pSource, void* pExtra);   // 0x00000001405F42B0
int sub_0000000140C33A60(char* szBuffer, const char* szFormat, ...);   // 0x0000000140C33A60
void sub_00000001406100A0(void* pQueue);   // 0x00000001406100A0

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_140C2EED0(Widget* pPanel, const char* szName)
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

// 0x0000000140C2EED0
void sub_0000000140C2EED0(Panel_140C2EED0* pPanel)
{
    sub_0000000140C30990(pPanel);
    pPanel->pList = FindTyped_140C2EED0<EnumType_0000000140122310, sub_000000014060F1E0>(pPanel, "ListContainer");
    sub_00000001405F42B0(pPanel->tMenu, const_cast<char*>("Menu\\partybar"), nullptr);
    char szName[16] = {};
    for (int i = 0; i < 3; ++i)
    {
        sub_0000000140C33A60(szName, "PartyBorder%d", i);
        pPanel->aBorders[i] = FindTyped_140C2EED0<WidgetType, sub_00000001405FC540>(pPanel, szName);
        if (pPanel->aBorders[i])
        {
            pPanel->aBorders[i]->SetVisible(false);
            pPanel->aBorders[i]->SetEnabled(false);
        }
    }
    for (int i = 0; i < pPanel->nRows; ++i)
        sub_00000001406100A0(pPanel->pList);
}
