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
void* StrGetStringByKey(const StringView_1401A9400* pName);   // 0x0000000140477D70
// iblis: differs this unit declares it on its own view of the same types
struct String_1400357E0
{
    char a00[0x20];
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct Panel_140607800
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void SetVisible(bool bVisible);     // 0x50
    char pad08[0x88 - 0x08];
    String_1400357E0 tText;                          // 0x88
    void sub_0000000140607800();                // 0x0000000140607800
    void SetText(const char* pText)
    {
        tText.assign(pText, *pText ? strlen(pText) : 0);
        sub_0000000140607800();
    }
};

namespace {
struct Popup_140C864C0
{
    char pad000[0x170];
    int nSound;                                 // 0x170
    char pad174[0x0C];
    float fDuration;                            // 0x180
    char pad184[0x0C];
    bool bSecond;                               // 0x190
    char pad191[0x03];
    int nBinding;                               // 0x194
    unsigned long long nHideTime;               // 0x198
    Panel_140607800* pLabel;                    // 0x1A0
    char pad1A8[0x02];
    bool bChanged;                              // 0x1AA

    __declspec(noinline) void Show(const char* szText);
};

// Verified body of the function this one ends in, kept here so that the compiler knows it keeps no pointer.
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
        struct { const char* v; } pText = { static_cast<const char*>(StrGetStringByKey(&tName)) };
        pPanel->tText.assign(pText.v, *pText.v ? strlen(pText.v) : 0);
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
}

// non-original: noalias stands for what the link knew, that this function only writes through its argument and keeps no pointer.
__declspec(noalias) bool sub_000000014012F500(int nCommand, int nSlot, unsigned short wKey, const char** pszConflict);   // 0x000000014012F500
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180

// Gives the command that is being set the pressed key, with a sound, and shows what the key was used for before.
// 0x0000000140C86440
void sub_0000000140C86440(Popup_140C864C0* pThis, unsigned short wKey)
{
    const char* szConflict = nullptr;
    if (sub_000000014012F500(pThis->nBinding, pThis->bSecond ? 1 : 0, wKey, &szConflict))
    {
        pThis->nBinding = 69;
        SOUNDINST_PlaySound(pThis->nSound, nullptr, nullptr, nullptr, false);
        if (!szConflict)
            pThis->bChanged = true;
    }
    pThis->Show(szConflict);
}
