struct Settings_140C3E670
{
    unsigned long long a[0x258 / 8];
};
extern Settings_140C3E670 g_00000001419991D0;   // 0x00000001419991D0

struct Result_1401CF470
{
    char aData[0x10];
};
Result_1401CF470 sub_00000001401CF470(void* pSource, int nA, int nB, int nCount, int nUnused, int nMode);   // 0x00000001401CF470

struct View_140C3E670
{
    char pad000[0x6C0];
    Settings_140C3E670 tSettings;           // 0x6C0
    char pad918[0x960 - 0x918];
    int n960;                               // 0x960
    int n964;                               // 0x964
    int nCount;                             // 0x968
    int nLimit;                             // 0x96C

    Result_1401CF470 sub_0000000140C3E670(void* pSource);
};
// n760 lives inside the settings block
#define VIEW_MODE(p) (*reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x760))

// Restores the default settings, forces mode 1 while under the limit, and builds the result from the source.
// 0x0000000140C3E670
Result_1401CF470 View_140C3E670::sub_0000000140C3E670(void* pSource)
{
    tSettings = g_00000001419991D0;
    int nMode;
    if (nCount < nLimit)
    {
        nMode = 1;
        VIEW_MODE(this) = nMode;
    }
    else
        nMode = VIEW_MODE(this);
    return sub_00000001401CF470(pSource, n960, n964, nCount, 0, nMode);
}
