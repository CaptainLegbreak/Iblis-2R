// Ported from D2R 93847 0x00000001401E78B0 by tools/port93847.py (pair: shared callees, high). The 93847 comments below are kept.
// UNPAIRED markers (put this build's address there): 0x000000014008B2D0, 0x000000014013AA50, 0x000000014013ABC0, 0x0000000140159D20, 0x000000014015A020, 0x00000001401E6560, 0x00000001401E7160, 0x0000000140388A70, 0x00000001408561B0, 0x0000000140859710, 0x000000014120D700
// INLINE? 0x000000014008B2D0 has no pair here, and 93847 verified it: refs/d2r93847/inline/14008B2D0.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x000000014013ABC0 has no pair here, and 93847 verified it: refs/d2r93847/inline/14013ABC0.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x00000001401E6560 has no pair here, and 93847 verified it: refs/d2r93847/inline/1401E6560.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x0000000140388A70 has no pair here, and 93847 verified it: refs/d2r93847/inline/140388A70.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// 0x00000001401A5DF0  D2Client\src\UI\Widgets\HireablesPanel.cpp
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

int sub_000000014008B2D0_GetLocalPlayerId();   // 0xUNPAIRED_000000014008B2D0
D2UnitStrc* sub_00000001400F94C0_GetPlayer(int nUnitId);   // 0x00000001400F94C0
int sub_000000014013ABC0_FindPetId(D2UnitStrc* pUnit, int nPetClass, int bAny);   // 0xUNPAIRED_000000014013ABC0
int sub_00000001401E6560_GetPetIcon(HireablesPanel* pPanel, int nPetType, int nPetId, bool* pbFlag, int* pnSlot);   // 0xUNPAIRED_00000001401E6560
D2WidgetStrc* sub_00000001408561B0(D2WidgetListStrc* pList, int nIndex);   // 0xUNPAIRED_00000001408561B0
D2WidgetNodeStrc* sub_000000014066B5A0();   // 0x000000014066B5A0
void sub_0000000140859710(HireablesEntryWidget* pEntry, HireablesIcon* pIcon);   // 0xUNPAIRED_0000000140859710
bool sub_00000001401E7160(HireablesPanel* pPanel);   // 0xUNPAIRED_00000001401E7160
int sub_000000014120D700();   // 0xUNPAIRED_000000014120D700
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014027D6D0
D2UnitStrc* sub_0000000140388A70(D2InventoryStrc* pInventory);   // 0xUNPAIRED_0000000140388A70
bool sub_000000014015A020(D2UnitStrc* pItem);   // 0xUNPAIRED_000000014015A020
bool sub_0000000140159D20(D2UnitStrc* pItem, bool bFlag);   // 0xUNPAIRED_0000000140159D20
D2UnitStrc* sub_000000014006DD30_FindUnit(int nUnitId, int nUnitType);   // 0x000000014006DD30
D2WidgetStrc* sub_0000000140667550(D2WidgetStrc* pWidget, const char* szName);   // 0x0000000140667550
D2WidgetNodeStrc* sub_0000000140675C90();   // 0x0000000140675C90
const char* sub_00000001400765A0(D2UnitStrc* pUnit);   // 0x00000001400765A0
void sub_000000014005EDE0(HireablesTextWidget* pText, D2StringViewStrc* pString);   // 0x000000014005EDE0
D2WidgetNodeStrc* sub_00000001401F2700();   // 0x00000001401F2700
int sub_000000014013AA50(int nPetId);   // 0xUNPAIRED_000000014013AA50
void sub_00000001401F23D0(HireablesBarWidget* pBar, int nValue);   // 0x00000001401F23D0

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

// 0x00000001401A5DF0
bool sub_00000001401A5DF0(HireablesPanel* pPanel)
{
    const int nPetId = sub_000000014013ABC0_FindPetId(sub_00000001400F94C0_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()), 7, 0);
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
                sub_00000001408561B0(reinterpret_cast<D2WidgetListStrc*>(pPanel), pPanel->nEntries), sub_000000014066B5A0);
            sub_0000000140859710(pEntry, &pPanel->pIcons[nIcon]);
            pPanel->pHirelingEntry = pEntry;

            float fAlpha;
            if (sub_00000001401E7160(pPanel))
            {
                if (pPanel->nFadeStart == 0)
                    pPanel->nFadeStart = sub_000000014120D700();

                D2UnitStrc* pItem = sub_0000000140388A70(UNITS_GetInventory(sub_00000001400F94C0_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()), __FILE__, 468));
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

            D2UnitStrc* pPet = sub_000000014006DD30_FindUnit(nPetId, 1);
            if (pPet)
            {
            pEntry->SetEnabled(true);
            pEntry->SetVisible(true);

            HireablesTextWidget* pName = WidgetCast<HireablesTextWidget>(sub_0000000140667550(pEntry, "Name"), sub_0000000140675C90);
            D2TextStyleStrc tStyle = pName->tStyle;
            memcpy(tStyle.tColor, pPanel->tNameColor, sizeof(tStyle.tColor));
            pName->tStyle = tStyle;

            const char* szName = sub_00000001400765A0(pPet);
            D2StringViewStrc tName;
            tName.szText = szName;
            tName.nLength = *szName ? strlen(szName) : 0;
            sub_000000014005EDE0(pName, &tName);

            sub_0000000140667550(pEntry, "Counter")->SetEnabled(false);

            HireablesBarWidget* pHealth = WidgetCast<HireablesBarWidget>(sub_0000000140667550(pEntry, "Health"), sub_00000001401F2700);
            sub_00000001401F23D0(pHealth, sub_000000014013AA50(nPetId));
            ++pPanel->nEntries;
            return true;
            }
            return false;
        }
}
