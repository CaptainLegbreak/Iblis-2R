extern "C" unsigned long long strlen(const char*);
struct StringView_1401A9400
{
    const char* pData;
    unsigned long long nSize;

    StringView_1401A9400(const char* szText)
    {
        pData = szText;
        nSize = *szText ? strlen(szText) : 0;
    }
    StringView_1401A9400(const StringView_1401A9400& t) : pData(t.pData), nSize(t.nSize) {}
};
const char* sub_0000000140477D70(StringView_1401A9400 tName);   // 0x0000000140477D70
// iblis: differs the name is passed by value (its copy constructor makes that an address), and the localized text is returned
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
struct Rule_140C7E2F0
{
    char unk0x00[0x30];
    int bHide;                              // 0x30

    bool Shows() const { return bHide == 0; }
};
struct RuleList_140C7E2F0
{
    Rule_140C7E2F0* pSelected;              // 0x00
};
struct Panel_140C7E2F0
{
    char unk0x000[0x170];
    RuleList_140C7E2F0* pRules;             // 0x170
    char unk0x178[0x28];
    TextBoxWidget* pDescription;            // 0x1A0
};

inline void SetText(TextBoxWidget* pTextBox, StringView_1401A9400 tText)
{
    pTextBox->tText.assign(tText.pData, tText.nSize);
    pTextBox->sub_0000000140607800();
}

// Describes the selected loot filter rule: whether it shows or hides gold.
// 0x0000000140C7E2F0
void sub_0000000140C7E2F0(Panel_140C7E2F0* pPanel)
{
    Rule_140C7E2F0* pRule = pPanel->pRules->pSelected;
    if (pRule)
    {
        TextBoxWidget* pTextBox = pPanel->pDescription;
        const char* szText;
        if (pRule->Shows())
            szText = sub_0000000140477D70("LootFilterShowGoldDesc");
        else
            szText = sub_0000000140477D70("LootFilterHideGoldDesc");
        SetText(pTextBox, szText);
    }
}
