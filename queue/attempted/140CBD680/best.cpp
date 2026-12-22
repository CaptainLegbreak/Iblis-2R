extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
struct StringView_1401EB9D0
{
    const char* pData;
    unsigned long long nSize;
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)

struct Panel_1406770C0
{
    char pad00[0x88];
    char tText[0x20];                           // 0x88
    void sub_00000001406770C0();                // 0x00000001406770C0
};

struct EnumType_000000014014D5A0
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_000000014014D5A0* pBase;           // 0x10
};
EnumType_000000014014D5A0* sub_0000000140CC33B0();   // 0x0000000140CC33B0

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
    virtual EnumType_000000014014D5A0* GetType();
    char unk0x08[0x49];
    bool visible;                               // 0x51
};
struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60

struct Object_140CC3770;
void sub_0000000140D118B0(Object_140CC3770* pObject);   // 0x0000000140D118B0
struct Owner_140CBD860;
void sub_0000000140CBD860(Owner_140CBD860* pOwner);   // 0x0000000140CBD860
struct Object;
void sub_000000014067BB50(Object* pObject, unsigned char nMode);   // 0x000000014067BB50
void sub_000000014015BEE0(int nMode, bool bFlag);   // 0x000000014015BEE0

inline bool IsRewardsPanel(Widget* pWidget)
{
    EnumType_000000014014D5A0* pWanted = sub_0000000140CC33B0();
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

struct ChroniclePanel_140CBD680
{
    char unk0x000[0x1B8];
    Object* pRewardsToggle;                     // 0x1B8
    Panel_1406770C0* pRewardsButton;            // 0x1C0
    char unk0x1C8[0x2E1 - 0x1C8];
    bool bRewardsOpen;                          // 0x2E1
    bool bShown;                                // 0x2E2
};

// Refreshes the chronicle panel: records whether the rewards panel is open, sets the rewards toggle to match and
// labels its button "close" or "view" accordingly.
// 0x0000000140CBD680
void sub_0000000140CBD680(ChroniclePanel_140CBD680* pPanel)
{
    sub_0000000140D118B0((Object_140CC3770*)pPanel);
    sub_0000000140CBD860((Owner_140CBD860*)pPanel);
    Widget* pRewards;
    *(volatile bool*)&pPanel->bRewardsOpen = g_0000000141EF6910
        && (pRewards = sub_000000014068FC60(g_0000000141EF6910, "ChronicleRewardsPanel"))
        && IsRewardsPanel(pRewards)
        && pRewards->visible;
    if (!pPanel->bShown)
        pPanel->bShown = true;
    if (pPanel->pRewardsToggle)
    {
        sub_000000014067BB50(pPanel->pRewardsToggle, pPanel->bRewardsOpen);
        Panel_1406770C0* pButton = pPanel->pRewardsButton;
        if (pButton)
        {
            StringView_1401EB9D0 tName;
            if (pPanel->bRewardsOpen)
            {
                tName.pData = "CloseRewardsButton";
                tName.nSize = 0x12;
            }
            else
            {
                tName.pData = "ViewRewardsButton";
                tName.nSize = 0x11;
            }
            const char* pText = static_cast<const char*>(sub_00000001404C3C50(&tName));
            sub_0000000140069E00(pButton->tText, pText, *pText ? strlen(pText) : 0);
            pButton->sub_00000001406770C0();
        }
    }
    sub_000000014015BEE0(0, true);
}
