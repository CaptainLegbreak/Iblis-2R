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

struct Panel_140C34090 : Widget
{
    char unk0x008[0x170 - 0x8];
    Widget* pInfoText;                      // 0x170
    Widget* pBatteryInfoText;               // 0x178
    Widget* pTerrorZoneInfoText;            // 0x180
    Widget* pHostileWarning;                // 0x188
    Widget* pDurabilityWarning;             // 0x190
};

Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it

// Finds the named descendant when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140C34090(Panel_140C34090* pPanel, const char* szName)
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

// Looks up the info texts and the two warnings.
// 0x0000000140C34090
void sub_0000000140C34090(Panel_140C34090* pPanel)
{
    pPanel->pInfoText = FindTyped_140C34090<sub_00000001406063D0>(pPanel, "InfoText");
    pPanel->pBatteryInfoText = FindTyped_140C34090<sub_00000001406063D0>(pPanel, "BatteryInfoText");
    pPanel->pTerrorZoneInfoText = FindTyped_140C34090<sub_00000001406063D0>(pPanel, "TerrorZoneInfoText");
    pPanel->pHostileWarning = UI_FindDescendantByName(pPanel, "HostileWarning");
    pPanel->pDurabilityWarning = UI_FindDescendantByName(pPanel, "DurabilityWarning");
}
