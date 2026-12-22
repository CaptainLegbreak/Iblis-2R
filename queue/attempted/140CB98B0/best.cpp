struct Settings_140CB98B0
{
    unsigned long long a[0x258 / 8];
};
extern Settings_140CB98B0 g_0000000141A883D0;   // 0x0000000141A883D0

struct Result_1402124E0
{
    char aData[0x10];
};
Result_1402124E0 sub_00000001402124E0(void* pSource, int nA, int nB, int nCount, int nUnused, int nMode);   // 0x00000001402124E0

struct View_140CB98B0
{
    char pad000[0x6C0];
    Settings_140CB98B0 tSettings;           // 0x6C0
    char pad918[0x960 - 0x918];
    int n960;                               // 0x960
    int n964;                               // 0x964
    int nCount;                             // 0x968
    int nLimit;                             // 0x96C

    Result_1402124E0 sub_0000000140CB98B0(void* pSource);
};
// n760 lives inside the settings block
#define VIEW_MODE(p) (*reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x760))

// Restores the default settings, forces mode 1 while under the limit, and builds the result from the source.
// 0x0000000140CB98B0
Result_1402124E0 View_140CB98B0::sub_0000000140CB98B0(void* pSource)
{
    tSettings = g_0000000141A883D0;
    int nMode;
    if (nCount < nLimit)
    {
        nMode = 1;
        VIEW_MODE(this) = nMode;
    }
    else
        nMode = VIEW_MODE(this);
    return sub_00000001402124E0(pSource, n960, n964, nCount, 0, nMode);
}
