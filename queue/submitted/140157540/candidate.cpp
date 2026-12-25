union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

// Inlined across files (LTCG).
struct Instance_14152C930
{
    char pad0000[0x672E];
    unsigned short nLoading;                // 0x672E
};
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
int sub_00000001400D0630(char* pBuffer, const char* pFormat, ...);   // 0x00000001400D0630
bool PALETTE_LoadPaletteFiles(const char* szPath);   // 0x0000000140660330
static int g_0000000141DEAC90;   // 0x0000000141DEAC90
struct Manager_C84210
{
    char pad00[0x18];
    unsigned long long nLoadStart;               // 0x18

};
Manager_C84210* sub_0000000140C088E0();   // 0x0000000140C088E0
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();                  // +0x10
    virtual void Slot3(); virtual void Slot4(); virtual void Slot5();
    virtual void Open();                    // +0x30
    char pad008[0x50 - 0x08];
    bool active;                          // 0x50
};
struct Bar_140157540
{
    char pad00[0x90];
    int nValue;                             // 0x90
};
struct Panel_140157540
{
    char pad000[0x58];
    Widget** ppChildren;                    // 0x058
    unsigned long long nChildren;           // 0x060
    char pad068[0x168 - 0x68];
    Bar_140157540* pBar;                     // 0x168
};


inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    return 1000000000ull * (nCounter / nFrequency) + 1000000000ull * (nCounter % nFrequency) / nFrequency;
}
// Opens the loading screen: its palette, the time it started and an empty bar.
// 0x0000000140157540
void sub_0000000140157540(Panel_140157540* pPanel)
{
    sub_00000001407EA880()->nLoading = 2;
    char szPalette[260];
    sub_00000001400D0630(szPalette, "%s\\Palette\\Loading\\pal.dat", "data\\global");
    char szTables[260];
    sub_00000001400D0630(szTables, "%s\\Palette\\Loading\\pal.pl2", "data\\global");
    PALETTE_LoadPaletteFiles(szTables);
    unsigned long long nNow = TIME_GetNanoseconds();
    sub_0000000140C088E0()->nLoadStart = nNow;
    g_0000000141DEAC90 = 0;

    if (pPanel->pBar)
        pPanel->pBar->nValue = 0;
    Widget** const ppEnd = pPanel->ppChildren + pPanel->nChildren;
    for (Widget** ppChild = pPanel->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->active)
            (*ppChild)->Open();
    }
}
