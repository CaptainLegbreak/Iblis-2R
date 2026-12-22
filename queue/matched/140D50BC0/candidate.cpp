struct sub_0000000140D549A0_Object;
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
    virtual void Slot9();
    virtual void Slot10();
    virtual WidgetType* GetType();          // +0x58
};

struct Panel_140D50BC0 : Widget
{
    char unk0x008[0x168 - 0x8];
    Widget* pGamesList;                     // 0x168
    Widget* pPlayersList;                   // 0x170
    Widget* pGameDescriptionContainer;      // 0x178
    Widget* pDetailsTabs;                   // 0x180
    Widget* pJoinButton;                    // 0x188
    Widget* pNameInput;                     // 0x190
    Widget* pPasswordInput;                 // 0x198
    Widget* pSearchInput;                   // 0x1A0
    Widget* pDifficultyDropdown;            // 0x1A8
    char unk0x1B0[0x228 - 0x1B0];
    Widget* pRefresh;                       // 0x228
    Widget* pDesecratedCheckbox;            // 0x230
};

Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_000000014067EB70();   // 0x000000014067EB70
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_0000000140668440();   // 0x0000000140668440
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_0000000140681A50();   // 0x0000000140681A50
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_00000001406C5290();   // 0x00000001406C5290
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_00000001406B8F80();   // 0x00000001406B8F80
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
void sub_0000000140D549A0(sub_0000000140D549A0_Object* pPanel);   // 0x0000000140D549A0

// Finds the named descendant when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140D50BC0(Panel_140D50BC0* pPanel, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pPanel, szName);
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

// Looks up the panel's child widgets by name.
// 0x0000000140D50BC0
void sub_0000000140D50BC0(Panel_140D50BC0* pPanel)
{
    pPanel->pGamesList = FindTyped_140D50BC0<sub_000000014067EB70>(pPanel, "GamesList");
    pPanel->pPlayersList = FindTyped_140D50BC0<sub_000000014067EB70>(pPanel, "PlayersList");
    pPanel->pGameDescriptionContainer = UI_FindDescendantByName(pPanel, "GameDescriptionContainer");
    pPanel->pDetailsTabs = FindTyped_140D50BC0<sub_0000000140668440>(pPanel, "DetailsTabs");
    pPanel->pJoinButton = FindTyped_140D50BC0<sub_000000014066C0A0>(pPanel, "JoinButton");
    pPanel->pNameInput = FindTyped_140D50BC0<sub_0000000140681A50>(pPanel, "NameInput");
    pPanel->pPasswordInput = FindTyped_140D50BC0<sub_0000000140681A50>(pPanel, "PasswordInput");
    pPanel->pSearchInput = FindTyped_140D50BC0<sub_0000000140681A50>(pPanel, "SearchInput");
    pPanel->pDifficultyDropdown = FindTyped_140D50BC0<sub_00000001406C5290>(pPanel, "DifficultyDropdown");
    pPanel->pRefresh = FindTyped_140D50BC0<sub_000000014066C0A0>(pPanel, "Refresh");
    pPanel->pDesecratedCheckbox = FindTyped_140D50BC0<sub_00000001406B8F80>(pPanel, "DesecratedCheckbox");
    sub_0000000140D549A0(reinterpret_cast<sub_0000000140D549A0_Object*>(pPanel));
}
