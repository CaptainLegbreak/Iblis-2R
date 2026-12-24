union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860
__forceinline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const struct { unsigned long long v; } nWhole = { nCounter / nFrequency };
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole.v * 1000000000 + nPart * 1000000000 / nFrequency;
}

extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
struct StringView_1401A9400
{
    const char* pData;
    unsigned long long nSize;
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)

struct Panel_140607800
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void SetVisible(bool bVisible);     // 0x50
    char pad08[0x88 - 0x08];
    char tText[0x20];                           // 0x88
    void sub_0000000140607800();                // 0x0000000140607800
    void SetText(const char* pText)
    {
        sub_00000001400648B0(tText, pText, *pText ? strlen(pText) : 0);
        sub_0000000140607800();
    }
};

struct Popup_140C864C0
{
    char pad000[0x180];
    float fDuration;                            // 0x180
    char pad184[0x198 - 0x184];
    unsigned long long nHideTime;               // 0x198
    Panel_140607800* pLabel;                    // 0x1A0

    void Show(const char* szText);
};

// 0x0000000140C864C0
void Popup_140C864C0::Show(const char* szText)
{
    Panel_140607800* pPanel = pLabel;
    if (!pPanel)
        return;
    if (szText)
    {
        StringView_1401A9400 tName;
        tName.pData = szText;
        struct { unsigned long long v; } nLength = { *szText ? strlen(szText) : 0 };
        tName.nSize = nLength.v;
        struct { const char* v; } pText = { static_cast<const char*>(sub_0000000140477D70(&tName)) };
        sub_00000001400648B0(pPanel->tText, pText.v, *pText.v ? strlen(pText.v) : 0);
        pPanel->sub_0000000140607800();
        pLabel->SetVisible(true);
        struct { long long v; } nDelay = { static_cast<long long>(fDuration * 1000000000.0f) };
        nHideTime = TIME_GetNanoseconds() + nDelay.v;
    }
    else
    {
        pPanel->SetVisible(false);
    }
}

