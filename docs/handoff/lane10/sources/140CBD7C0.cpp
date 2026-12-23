extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)

struct StringView_1401EB9D0
{
    const char* pData;                                 // +0x00
    unsigned long long nSize;                          // +0x08

    template <unsigned long long N>
    StringView_1401EB9D0(const char (&szText)[N]) : pData(szText), nSize(N - 1) {}
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)

struct Panel_1406770C0
{
    char _unk0x000[0x88];
    char tText[0x20];                                  // +0x088

    void sub_00000001406770C0();   // 0x00000001406770C0
};

struct Season_140CBD7C0
{
    char _unk0x000[0x1C0];
    Panel_1406770C0* pButtonText;                      // +0x1C0
    char _unk0x1C8[0x2E1 - 0x1C8];
    bool bRewardsShown;                                // +0x2E1

    void UpdateButton();
};

// The localized text of a name.
inline const char* Localize_140CBD7C0(const StringView_1401EB9D0& tName)
{
    return static_cast<const char*>(sub_00000001404C3C50(&tName));
}

inline StringView_1401EB9D0 Name_140CBD7C0(bool bShown)
{
    if (bShown)
        return "CloseRewardsButton";
    return "ViewRewardsButton";
}

// Labels the rewards button by what a press would do now.
// 0x0000000140CBD7C0
void Season_140CBD7C0::UpdateButton()
{
    Panel_1406770C0* const pText = pButtonText;
    if (!pText)
        return;
    const char* const szText = Localize_140CBD7C0(Name_140CBD7C0(bRewardsShown));
    sub_0000000140069E00(pText->tText, szText, *szText ? strlen(szText) : 0);
    pText->sub_00000001406770C0();
}
