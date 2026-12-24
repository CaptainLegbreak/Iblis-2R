// The stash tab that was asked for flashes: works out how bright from the time since the last frame, and stops after a while.
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38
__forceinline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
struct EnumType_000000014014D5A0;
WidgetType* sub_0000000140668440();   // 0x0000000140668440
struct Flash_1401E7F90 : Widget
{
    char pad68[0x94 - 0x68];
    float fAlpha;                           // 0x94
};
struct Tabs_1401E7F90 : Widget
{
    char pad68[0xE48 - 0x68];
    Flash_1401E7F90* aFlashes[9];                   // 0xE48
    bool aFlashing[9];                      // 0xE90

    __forceinline void Stop(unsigned char nTab)
    {
        aFlashing[nTab] = false;
        if (Flash_1401E7F90* pFlash = aFlashes[nTab])
        {
            pFlash->fAlpha = 1.0f;
            pFlash->SetVisible(false);
            pFlash->SetEnabled(false);
        }
    }
    __forceinline void SetAlpha(unsigned char nTab, float fAlpha)
    {
        if (Flash_1401E7F90* pFlash = aFlashes[nTab])
            pFlash->fAlpha = Clamp_1401E7F90(fAlpha, 0.0f, 1.0f);
    }
    static const float& Clamp_1401E7F90(const float& f, const float& fLow, const float& fHigh) { return fLow > f ? fLow : Min_1401E7F90(f, fHigh); }
    static const float& Min_1401E7F90(const float& a, const float& b) { return a > b ? b : a; }
};
struct Panel_1401E7F90 : Widget
{
    char pad68[0x240 - 0x68];
    float fFlashTime;                       // 0x240
    unsigned long long nLastTime;           // 0x248
    char pad250[8];
    unsigned long long nEndTime;            // 0x258
    unsigned char nTab;                     // 0x260
    unsigned long long nPhase;              // 0x268
    bool bFading;                           // 0x270
};

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_1401E7F90(Widget* pPanel, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pPanel, szName);
    if (pChild)
    {
        WidgetType* pWanted = reinterpret_cast<WidgetType*>(pfnType());
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pChild;
        }
    }
    return nullptr;
}

// 0x00000001401E7F90
void sub_00000001401E7F90(Panel_1401E7F90* pPanel)
{
    const unsigned long long nNow = TIME_GetNanoseconds();
    const unsigned long long nPassed = nNow - pPanel->nLastTime;
    pPanel->nLastTime = nNow;
    if (pPanel->nTab >= 5)
        return;
    Tabs_1401E7F90* pTabs = static_cast<Tabs_1401E7F90*>(FindTyped_1401E7F90<WidgetType, sub_0000000140668440>(pPanel, "BankTabs"));
    unsigned long long nPhase = 0;
    if (nNow >= pPanel->nEndTime)
    {
        if (pTabs)
            pTabs->Stop(pPanel->nTab);
        pPanel->nPhase = nPhase;
        pPanel->nTab = 5;
        return;
    }
    const unsigned long long nWhole = static_cast<unsigned long long>(pPanel->fFlashTime * 1000000000.0);
    if (pPanel->bFading)
    {
        nPhase = pPanel->nPhase + nPassed;
        if (nPhase >= nWhole)
        {
            pPanel->bFading = false;
            nPhase = nWhole;
        }
    }
    else if (nPassed >= pPanel->nPhase)
        pPanel->bFading = true;
    else
        nPhase = pPanel->nPhase - nPassed;
    pPanel->nPhase = nPhase;
    const float fAlpha = nWhole ? static_cast<float>(nPhase) / static_cast<float>(nWhole) : 0.0f;
    pTabs->SetAlpha(pPanel->nTab, fAlpha);
}
