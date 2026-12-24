struct sub_0000000140CD0740_Object;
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

struct Panel_140CCCE20 : Widget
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

Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_000000014060F1E0();   // 0x000000014060F1E0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_00000001405F8B00();   // 0x00000001405F8B00
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_00000001406120A0();   // 0x00000001406120A0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_00000001406559B0();   // 0x00000001406559B0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_00000001406497D0();   // 0x00000001406497D0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
void sub_0000000140CD0740(sub_0000000140CD0740_Object* pPanel);   // 0x0000000140CD0740

// Finds the named descendant when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140CCCE20(Panel_140CCCE20* pPanel, const char* szName)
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
// 0x0000000140CCCE20
void sub_0000000140CCCE20(Panel_140CCCE20* pPanel)
{
    pPanel->pGamesList = FindTyped_140CCCE20<sub_000000014060F1E0>(pPanel, "GamesList");
    pPanel->pPlayersList = FindTyped_140CCCE20<sub_000000014060F1E0>(pPanel, "PlayersList");
    pPanel->pGameDescriptionContainer = UI_FindDescendantByName(pPanel, "GameDescriptionContainer");
    pPanel->pDetailsTabs = FindTyped_140CCCE20<sub_00000001405F8B00>(pPanel, "DetailsTabs");
    pPanel->pJoinButton = FindTyped_140CCCE20<sub_00000001405FC760>(pPanel, "JoinButton");
    pPanel->pNameInput = FindTyped_140CCCE20<sub_00000001406120A0>(pPanel, "NameInput");
    pPanel->pPasswordInput = FindTyped_140CCCE20<sub_00000001406120A0>(pPanel, "PasswordInput");
    pPanel->pSearchInput = FindTyped_140CCCE20<sub_00000001406120A0>(pPanel, "SearchInput");
    pPanel->pDifficultyDropdown = FindTyped_140CCCE20<sub_00000001406559B0>(pPanel, "DifficultyDropdown");
    pPanel->pRefresh = FindTyped_140CCCE20<sub_00000001405FC760>(pPanel, "Refresh");
    pPanel->pDesecratedCheckbox = FindTyped_140CCCE20<sub_00000001406497D0>(pPanel, "DesecratedCheckbox");
    sub_0000000140CD0740(reinterpret_cast<sub_0000000140CD0740_Object*>(pPanel));
}
