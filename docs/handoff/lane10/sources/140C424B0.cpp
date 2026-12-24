extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)

struct StringView_1401A9400
{
    const char* pData;                                 // +0x00
    unsigned long long nSize;                          // +0x08

    template <unsigned long long N>
    StringView_1401A9400(const char (&szText)[N]) : pData(szText), nSize(N - 1) {}
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)

struct Panel_140607800
{
    char _unk0x000[0x88];
    char tText[0x20];                                  // +0x088

    void sub_0000000140607800();   // 0x0000000140607800
};

struct Season_140C424B0
{
    char _unk0x000[0x1C0];
    Panel_140607800* pButtonText;                      // +0x1C0
    char _unk0x1C8[0x2E1 - 0x1C8];
    bool bRewardsShown;                                // +0x2E1

    void UpdateButton();
};

// The localized text of a name.
inline const char* Localize_140C424B0(const StringView_1401A9400& tName)
{
    return static_cast<const char*>(sub_0000000140477D70(&tName));
}

inline StringView_1401A9400 Name_140C424B0(bool bShown)
{
    if (bShown)
        return "CloseRewardsButton";
    return "ViewRewardsButton";
}

// Labels the rewards button by what a press would do now.
// 0x0000000140C424B0
void Season_140C424B0::UpdateButton()
{
    Panel_140607800* const pText = pButtonText;
    if (!pText)
        return;
    const char* const szText = Localize_140C424B0(Name_140C424B0(bRewardsShown));
    sub_00000001400648B0(pText->tText, szText, *szText ? strlen(szText) : 0);
    pText->sub_0000000140607800();
}
