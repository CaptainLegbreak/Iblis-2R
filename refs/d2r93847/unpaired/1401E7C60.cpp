// 0x00000001401E7C60  Source/D2Client/UI/Widgets/HireablesPanel.cpp
// D2R-only (hireables panel). Adds one entry per pet of a class: collects {id, icon, slot, flag} records of the local
// player's pets of the type into a local blz vector with 3 inline slots (0x1401E8C00 is the visitor that pushes
// them), then for each record, while the panel has room, fills the panel's next entry as 0x1401E8750 does (icon,
// alpha, "Name" in the panel colour with the slot string, "Counter" hidden, "Health" from the pet's life when the
// record's flag is set). The vector frees its block unless it is the inline storage. True when an entry was added.

typedef unsigned long long size_t;
extern "C" size_t strlen(const char*);
extern "C" void* memcpy(void*, const void*, size_t);
#pragma intrinsic(strlen)
#pragma intrinsic(memcpy)

struct D2UnitStrc;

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
    char _unk0x000[0x16C];
    int nMaxEntries;                                   // +0x16C
    char _unk0x170[0x19C - 0x170];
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

struct D2ClientGlobalsStrc
{
    char _unk0x000[0x9CF];
    unsigned char nDataFlag;                           // +0x9CF
};

struct D2PetTypeTxt;

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, size_t nSize, size_t nAlign);   // +0x08
    void (*pReserved10[2])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);                    // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct HireablesPetIcon
{
    HireablesPetIcon() {}

    int nPetId;                                      // +0x00
    int nIcon;                                       // +0x04
    int nSlot;                                       // +0x08
    bool bFlag;                                      // +0x0C
};

// a blz vector with 3 inline slots
struct HireablesPetIconList
{
    HireablesPetIcon* pData;                         // +0x00
    size_t nSize;                                    // +0x08
    size_t nCapacity : 63;                           // +0x10
    size_t bInline : 1;
    HireablesPetIcon aInline[3];                     // +0x18

    HireablesPetIconList() : pData(aInline), nSize(0), nCapacity(3), bInline(1)
    {
    }

    ~HireablesPetIconList()
    {
        if (!bInline)
        {
            HireablesPetIcon* pOld = pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pOld);
        }
    }
};

struct HireablesPetIconCollector
{
    HireablesPanel* pPanel;                          // +0x00
    int nPetType;                                    // +0x08
    HireablesPetIconList* pIcons;                    // +0x10
};

D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2PetTypeTxt* sub_000000014013A4F0_GetPetTypeRecord(unsigned char nDataFlag, int nPetClass);   // 0x000000014013A4F0
void sub_000000014013ADD0_ForPetsOfClass(D2UnitStrc* pUnit, void (*pfCallback)(D2UnitStrc*, D2UnitStrc*, void*), void* pContext, int nPetType, bool bCheck);   // 0x000000014013ADD0
void sub_00000001401E8C00(D2UnitStrc* pUnit, D2UnitStrc* pPet, void* pArg);   // 0x00000001401E8C00
// iblis: differs passed as 0x14013ADD0's pet callback, whose verified type takes the owner unit first (the submitted definition types it void*)
D2WidgetStrc* sub_00000001408561B0(D2WidgetListStrc* pList, int nIndex);   // 0x00000001408561B0
D2WidgetNodeStrc* sub_0000000140859070();   // 0x0000000140859070
void sub_0000000140859710(HireablesEntryWidget* pEntry, HireablesIcon* pIcon);   // 0x0000000140859710
D2WidgetStrc* sub_0000000140856220(D2WidgetStrc* pWidget, const char* szName);   // 0x0000000140856220
D2WidgetNodeStrc* sub_000000014086D960();   // 0x000000014086D960
void sub_000000014086DD50(D2TextWidgetStrc* pWidget, const D2StringViewStrc* pText);   // 0x000000014086DD50
unsigned short sub_00000001401E66C0_GetSlotString(HireablesPanel* pPanel, int nId, int nSlot);   // 0x00000001401E66C0
// Call redirected by D2RLoader to D2RCore; the original callee (a string-table lookup by id) is unknown.
const char* D2LANG_GetStringById_Unknown(unsigned short nStringId);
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

// 0x00000001401E7C60
bool sub_00000001401E7C60(HireablesPanel* pPanel, int nPetType)
{
    bool bAdded = false;
    D2UnitStrc* pPlayer = sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId());
    const unsigned char nDataFlag = sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId())
        ? UNITS_GetDataSet(sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()))
        : sub_0000000140076010_GetClientGlobals()->nDataFlag;
    if (!sub_000000014013A4F0_GetPetTypeRecord(nDataFlag, nPetType))
    {
        return false;
    }

    HireablesPetIconList tIcons;
    HireablesPetIconCollector tCollector;
    tCollector.pPanel = pPanel;
    tCollector.nPetType = nPetType;
    tCollector.pIcons = &tIcons;
    sub_000000014013ADD0_ForPetsOfClass(pPlayer, sub_00000001401E8C00, &tCollector, nPetType, false);

    for (HireablesPetIcon* pIcon = tIcons.pData, *pEnd = tIcons.pData + tIcons.nSize; pIcon != pEnd; ++pIcon)
    {
        if (pPanel->nEntries >= pPanel->nMaxEntries)
        {
            break;
        }

        HireablesEntryWidget* pEntry = WidgetCast<HireablesEntryWidget>(
            sub_00000001408561B0(reinterpret_cast<D2WidgetListStrc*>(pPanel), pPanel->nEntries), sub_0000000140859070);
        pEntry->SetEnabled(true);
        pEntry->SetVisible(true);
        sub_0000000140859710(pEntry, &pPanel->pIcons[pIcon->nIcon]);
        pEntry->fAlpha = pPanel->fFadedAlpha;

        D2TextWidgetStrc* pName = WidgetCast<D2TextWidgetStrc>(sub_0000000140856220(pEntry, "Name"), sub_000000014086D960);
        D2TextStyleStrc tStyle = pName->tStyle;
        memcpy(tStyle.tColor, pPanel->tNameColor, sizeof(tStyle.tColor));
        pName->tStyle = tStyle;
        SetWidgetText(pName, "");

        const unsigned short wString = sub_00000001401E66C0_GetSlotString(pPanel, nPetType, pIcon->nSlot);
        if (wString && wString != 0x1506)
        {
            D2StringViewStrc tSlot;
            tSlot.szText = D2LANG_GetStringById_Unknown(wString);
            tSlot.nLength = *tSlot.szText ? strlen(tSlot.szText) : 0;
            sub_000000014086DD50(pName, &tSlot);
        }

        WidgetCast<D2TextWidgetStrc>(sub_0000000140856220(pEntry, "Counter"), sub_000000014086D960)->SetEnabled(false);

        HireablesBarWidget* pHealth = WidgetCast<HireablesBarWidget>(sub_0000000140856220(pEntry, "Health"), sub_00000001402AC560);
        sub_00000001402AC890(pHealth, pIcon->bFlag ? sub_000000014013AA50(pIcon->nPetId) : 0);
        ++pPanel->nEntries;
        bAdded = true;
    }

    return bAdded;
}
