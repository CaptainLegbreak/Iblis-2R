// 0x00000001401E78B0  D2Client\src\UI\Widgets\HireablesPanel.cpp
// D2R-only (hireables panel). Adds the local player's hireling (pet type 7) as the panel's next entry: sets the
// entry's icon, fades it unless an item is on the cursor or the delay ran out, then fills the entry's "Name"
// (panel colour, unit name), hides "Counter" and sets "Health" from the pet's life. False when there is no
// hireling, no icon or no unit; the widget casts walk the type chain as in 0x1401E5B90.

typedef unsigned long long size_t;
extern "C" size_t strlen(const char*);
extern "C" void* memcpy(void*, const void*, size_t);
#pragma intrinsic(strlen)
#pragma intrinsic(memcpy)

struct D2UnitStrc;
struct D2InventoryStrc;

struct D2WidgetNodeStrc
{
    unsigned char pad0000[0x10];
    D2WidgetNodeStrc* pParent;
};

struct D2WidgetStrc
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void SetVisible(bool bVisible);
    virtual void SetEnabled(bool bEnabled);
    virtual D2WidgetNodeStrc* GetNode();
};

struct D2WidgetListStrc;

struct D2TextStyleStrc
{
    unsigned char pad00[0x08];
    unsigned char tColor[0x10];                        // +0x08
    unsigned char pad18[0xA0 - 0x18];
};

struct D2StringViewStrc
{
    const char* szText;
    size_t nLength;
};

struct HireablesEntryWidget : D2WidgetStrc
{
    unsigned char pad0008[0x94 - 0x08];
    float fAlpha;                                      // +0x94
};

struct HireablesTextWidget : D2WidgetStrc
{
    unsigned char pad0008[0xB4 - 0x08];
    D2TextStyleStrc tStyle;                            // +0xB4
};

struct HireablesBarWidget : D2WidgetStrc
{
};

struct HireablesIcon
{
    char _unk0x00[0x10];
};

struct HireablesPanel
{
    char _unk0x000[0x19C];
    float fFadedAlpha;                                 // +0x19C
    int nFadeDelay;                                    // +0x1A0
    char _unk0x1A4[0x1B4 - 0x1A4];
    unsigned char tNameColor[0x10];                    // +0x1B4
    HireablesEntryWidget* pHirelingEntry;              // +0x1C8
    int nEntries;                                      // +0x1D0
    int nFadeStart;                                    // +0x1D4
    char _unk0x1D8[0x1E0 - 0x1D8];
    HireablesIcon* pIcons;                             // +0x1E0
};

int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
int sub_000000014013ABC0_FindPetId(D2UnitStrc* pUnit, int nPetClass, int bAny);   // 0x000000014013ABC0
int sub_00000001401E6560_GetPetIcon(HireablesPanel* pPanel, int nPetType, int nPetId, bool* pbFlag, int* pnSlot);   // 0x00000001401E6560
D2WidgetStrc* sub_00000001408561B0(D2WidgetListStrc* pList, int nIndex);   // 0x00000001408561B0
D2WidgetNodeStrc* sub_0000000140859070();   // 0x0000000140859070
void sub_0000000140859710(HireablesEntryWidget* pEntry, HireablesIcon* pIcon);   // 0x0000000140859710
bool sub_00000001401E7160(HireablesPanel* pPanel);   // 0x00000001401E7160
int sub_000000014120D700();   // 0x000000014120D700
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2UnitStrc* sub_0000000140388A70(D2InventoryStrc* pInventory);   // 0x0000000140388A70
bool sub_000000014015A020(D2UnitStrc* pItem);   // 0x000000014015A020
bool sub_0000000140159D20(D2UnitStrc* pItem, bool bFlag);   // 0x0000000140159D20
D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0
D2WidgetStrc* sub_0000000140856220(D2WidgetStrc* pWidget, const char* szName);   // 0x0000000140856220
D2WidgetNodeStrc* sub_000000014086D960();   // 0x000000014086D960
const char* sub_000000014009A1B0(D2UnitStrc* pUnit);   // 0x000000014009A1B0
void sub_000000014086DD50(HireablesTextWidget* pText, D2StringViewStrc* pString);   // 0x000000014086DD50
D2WidgetNodeStrc* sub_00000001402AC560();   // 0x00000001402AC560
int sub_000000014013AA50(int nPetId);   // 0x000000014013AA50
void sub_00000001402AC890(HireablesBarWidget* pBar, int nValue);   // 0x00000001402AC890

template <typename T>
static inline T* WidgetCast(D2WidgetStrc* pWidget, D2WidgetNodeStrc* (*pfGetType)())
{
    if (pWidget)
    {
        D2WidgetNodeStrc* pType = pfGetType();
        for (D2WidgetNodeStrc* pNode = pWidget->GetNode(); pNode; pNode = pNode->pParent)
        {
            if (pNode == pType)
                return static_cast<T*>(pWidget);
        }
    }
    return nullptr;
}

// 0x00000001401E78B0
bool sub_00000001401E78B0(HireablesPanel* pPanel)
{
    const int nPetId = sub_000000014013ABC0_FindPetId(sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()), 7, 0);
    if (nPetId == -1)
    {
        pPanel->nFadeStart = 0;
        return false;
    }

        const int nIcon = sub_00000001401E6560_GetPetIcon(pPanel, 7, nPetId, nullptr, nullptr);
        if (nIcon < 0)
        {
        pPanel->nFadeStart = 0;
        return false;
        }
        {
            HireablesEntryWidget* pEntry = WidgetCast<HireablesEntryWidget>(
                sub_00000001408561B0(reinterpret_cast<D2WidgetListStrc*>(pPanel), pPanel->nEntries), sub_0000000140859070);
            sub_0000000140859710(pEntry, &pPanel->pIcons[nIcon]);
            pPanel->pHirelingEntry = pEntry;

            float fAlpha;
            if (sub_00000001401E7160(pPanel))
            {
                if (pPanel->nFadeStart == 0)
                    pPanel->nFadeStart = sub_000000014120D700();

#line 468 "D2Client\\src\\UI\\Widgets\\HireablesPanel.cpp"
                D2UnitStrc* pItem = sub_0000000140388A70(UNITS_GetInventory(sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()), __FILE__, 468));
                if ((pItem && (sub_000000014015A020(pItem) || sub_0000000140159D20(pItem, true)))
                    || sub_000000014120D700() - pPanel->nFadeStart >= pPanel->nFadeDelay)
                    fAlpha = 1.0f;
                else
                    fAlpha = pPanel->fFadedAlpha;
            }
            else
            {
                pPanel->nFadeStart = 0;
                fAlpha = pPanel->fFadedAlpha;
            }
            pEntry->fAlpha = fAlpha;

            D2UnitStrc* pPet = sub_000000014009A5D0_FindUnit(nPetId, 1);
            if (pPet)
            {
            pEntry->SetEnabled(true);
            pEntry->SetVisible(true);

            HireablesTextWidget* pName = WidgetCast<HireablesTextWidget>(sub_0000000140856220(pEntry, "Name"), sub_000000014086D960);
            D2TextStyleStrc tStyle = pName->tStyle;
            memcpy(tStyle.tColor, pPanel->tNameColor, sizeof(tStyle.tColor));
            pName->tStyle = tStyle;

            const char* szName = sub_000000014009A1B0(pPet);
            D2StringViewStrc tName;
            tName.szText = szName;
            tName.nLength = *szName ? strlen(szName) : 0;
            sub_000000014086DD50(pName, &tName);

            sub_0000000140856220(pEntry, "Counter")->SetEnabled(false);

            HireablesBarWidget* pHealth = WidgetCast<HireablesBarWidget>(sub_0000000140856220(pEntry, "Health"), sub_00000001402AC560);
            sub_00000001402AC890(pHealth, sub_000000014013AA50(nPetId));
            ++pPanel->nEntries;
            return true;
            }
            return false;
        }
}
