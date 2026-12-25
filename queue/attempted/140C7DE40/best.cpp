#include <cstring>
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct TextBoxWidget
{
    char unk0x00[0x88];
    String_1400357E0 tText;                 // 0x88

    void sub_0000000140607800();   // 0x0000000140607800
};
inline void SetText(TextBoxWidget* pTextBox, const char* szText)
{
    pTextBox->tText.assign(szText, *szText ? strlen(szText) : 0);
    pTextBox->sub_0000000140607800();
}
struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nLength;             // 0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
struct Object;
struct ScrollController_140646BB0;
struct Filter_140C7DE40
{
    char pad000[0x30];
    int bHideGold;                          // 0x030
    char pad034[0x100 - 0x34];
    unsigned char bShow;                    // 0x100
    int nScroll;                            // 0x104
};
struct Panel_140C8A200;
struct Panel_140C7E210;
struct Panel_140C7DE40
{
    char pad000[0x170];
    Filter_140C7DE40** ppFilter;             // 0x170
    char pad178[0x10];
    Object* pButton;                        // 0x188
    ScrollController_140646BB0* pScroll;    // 0x190
    void* pText;                            // 0x198
    TextBoxWidget* pGoldText;               // 0x1A0
};
void sub_0000000140C8A200(Panel_140C8A200* pPanel);   // 0x0000000140C8A200
void sub_000000014060C1B0(Object* pObject, unsigned char nMode);   // 0x000000014060C1B0
void sub_0000000140646BB0(ScrollController_140646BB0* pThis, int nValue, bool bManual, bool bNotify);   // 0x0000000140646BB0
void sub_0000000140C7E210(Panel_140C7E210* pPanel, unsigned char bShow);   // 0x0000000140C7E210
// iblis: differs the flag is handed on as the byte it is kept in

// Shows the chosen loot filter on the panel: whether it's on, how far down it is and what the gold button does next.
// 0x0000000140C7DE40
void sub_0000000140C7DE40(Panel_140C7DE40* pPanel)
{
    sub_0000000140C8A200(reinterpret_cast<Panel_140C8A200*>(pPanel));
    Filter_140C7DE40** ppFilter = pPanel->ppFilter;
    if (!ppFilter || !pPanel->pScroll || !pPanel->pButton || !pPanel->pText)
        return;
    Filter_140C7DE40* pFilter = *ppFilter;
    if (pFilter)
    {
        const unsigned char bShow = pFilter->bShow;
        sub_000000014060C1B0(pPanel->pButton, bShow);
        sub_0000000140646BB0(pPanel->pScroll, pFilter->nScroll, true, true);
        sub_0000000140C7E210(reinterpret_cast<Panel_140C7E210*>(pPanel), bShow);
        pFilter = *pPanel->ppFilter;
        if (pFilter)
        {
            TextBoxWidget* pText = pPanel->pGoldText;
            StringView_1401A9400 tName;
            tName.nLength = 22;
            const char* szName = "LootFilterShowGoldDesc";
            if (pFilter->bHideGold)
                szName = "LootFilterHideGoldDesc";
            tName.pData = szName;
            SetText(pText, static_cast<const char*>(sub_0000000140477D70(&tName)));
        }
    }
}
