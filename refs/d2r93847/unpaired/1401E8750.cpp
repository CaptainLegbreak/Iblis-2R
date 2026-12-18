// 0x00000001401E8750  D2Client\src\UI\Widgets\HireablesPanel.cpp
// D2R-only (hireables panel). Adds an entry for a pet type: with bShowCount only when the player has such pets,
// showing their count in "Counter". Sets the entry's icon and faded alpha, the "Name" colour and the slot's
// string (0x1506 is skipped), and "Health" from the pet's life when it is the only one and its type shows health.
// Widget casts walk the type chain as in 0x1401E5B90.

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

    D2StringViewStrc()
    {
    }

    D2StringViewStrc(const char* szNewText) : szText(szNewText), nLength(*szNewText ? strlen(szNewText) : 0)
    {
    }
};

struct HireablesEntryWidget : D2WidgetStrc
{
    unsigned char pad0008[0x94 - 0x08];
    float fAlpha;                                      // +0x94
};

struct D2TextWidgetStrc : D2WidgetStrc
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
    char _unk0x1C4[0x1D0 - 0x1C4];
    int nEntries;                                      // +0x1D0
    int nFadeStart;                                    // +0x1D4
    char _unk0x1D8[0x1E0 - 0x1D8];
    HireablesIcon* pIcons;                             // +0x1E0
};

int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
int sub_000000014013A890(D2UnitStrc* pUnit, int nPetType, int bAny);   // 0x000000014013A890
int sub_000000014013ABC0_FindPetId(D2UnitStrc* pUnit, int nPetClass, int bAny);   // 0x000000014013ABC0
int sub_00000001401E6560_GetPetIcon(HireablesPanel* pPanel, int nPetType, int nPetId, bool* pbFlag, int* pnSlot);   // 0x00000001401E6560
D2WidgetStrc* sub_00000001401E5B90(D2WidgetListStrc* pList, int nIndex);   // 0x00000001401E5B90
void sub_0000000140859710(HireablesEntryWidget* pEntry, HireablesIcon* pIcon);   // 0x0000000140859710
D2WidgetStrc* sub_0000000140856220(D2WidgetStrc* pWidget, const char* szName);   // 0x0000000140856220
D2WidgetNodeStrc* sub_000000014086D960();   // 0x000000014086D960
void sub_000000014086DD50(D2TextWidgetStrc* pWidget, const D2StringViewStrc* pText);   // 0x000000014086DD50
unsigned short sub_00000001401E66C0_GetSlotString(HireablesPanel* pPanel, int nId, int nSlot);   // 0x00000001401E66C0
// Call redirected by D2RLoader to D2RCore; the original callee (a string-table lookup by id) is unknown.
const char* D2LANG_GetStringById_Unknown(unsigned short nStringId);
int sub_00000001400847F0(char* szBuffer, const char* szFormat, ...);   // 0x00000001400847F0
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

static inline void SetWidgetText(D2TextWidgetStrc* pWidget, const char* szText)
{
    const D2StringViewStrc tText(szText);
    sub_000000014086DD50(pWidget, &tText);
}

// 0x00000001401E8750
bool sub_00000001401E8750(HireablesPanel* pPanel, int nPetType, bool bShowCount)
{
    int nCount;
    if (bShowCount)
    {
        nCount = sub_000000014013A890(sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()), nPetType, 0);
        if (!nCount)
            return false;
    }
    else
    {
        nCount = 1;
    }

    bool bShowHealth = false;
    int nSlot = 0;
    const int nPetId = sub_000000014013ABC0_FindPetId(sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()), nPetType, 0);
    if (nPetId == -1)
        return false;

    const int nIcon = sub_00000001401E6560_GetPetIcon(pPanel, nPetType, nPetId, &bShowHealth, &nSlot);
    if (nIcon < 0)
        return false;

    HireablesEntryWidget* pEntry = static_cast<HireablesEntryWidget*>(
        sub_00000001401E5B90(reinterpret_cast<D2WidgetListStrc*>(pPanel), pPanel->nEntries));
    pEntry->SetEnabled(true);
    pEntry->SetVisible(true);
    sub_0000000140859710(pEntry, &pPanel->pIcons[nIcon]);
    pEntry->fAlpha = pPanel->fFadedAlpha;

    D2TextWidgetStrc* pName = WidgetCast<D2TextWidgetStrc>(sub_0000000140856220(pEntry, "Name"), sub_000000014086D960);
    D2TextStyleStrc tStyle = pName->tStyle;
    memcpy(tStyle.tColor, pPanel->tNameColor, sizeof(tStyle.tColor));
    pName->tStyle = tStyle;
    SetWidgetText(pName, "");

    const unsigned short wString = sub_00000001401E66C0_GetSlotString(pPanel, nPetType, nSlot);
    if (wString && wString != 0x1506)
    {
        D2StringViewStrc tView;
        tView.szText = D2LANG_GetStringById_Unknown(wString);
        tView.nLength = *tView.szText ? strlen(tView.szText) : 0;
        sub_000000014086DD50(pName, &tView);
    }

    D2TextWidgetStrc* pCounter = WidgetCast<D2TextWidgetStrc>(sub_0000000140856220(pEntry, "Counter"), sub_000000014086D960);
    if (bShowCount)
    {
        pCounter->SetEnabled(true);
        char szCount[256];
        sub_00000001400847F0(szCount, "%d", nCount);
        D2StringViewStrc tView;
        tView.szText = szCount;
        tView.nLength = *szCount ? strlen(szCount) : 0;
        sub_000000014086DD50(pCounter, &tView);
    }
    else
    {
        pCounter->SetEnabled(false);
    }

    HireablesBarWidget* pHealth = WidgetCast<HireablesBarWidget>(sub_0000000140856220(pEntry, "Health"), sub_00000001402AC560);
    int nHealth = 0;
    if (nCount == 1 && bShowHealth)
        nHealth = sub_000000014013AA50(nPetId);
    sub_00000001402AC890(pHealth, nHealth);
    ++pPanel->nEntries;
    return true;
}
