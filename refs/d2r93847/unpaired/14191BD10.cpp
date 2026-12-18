// 0x000000014191BD10  (D2R-only)
// A variant getter: the stored value (+0x28) when the variant holds kind 6 (+0x30), else the shared default at
// 0x143BF97F0, built on first use by 0x14191AC00. Written from the disassembly.

extern void* g_0000000143BF97F0;   // 0x0000000143BF97F0

void sub_000000014191AC00();   // 0x000000014191AC00

struct Variant14191BD10
{
    unsigned char pad00[0x28];
    void* pValue;                                      // +0x28
    int nKind;                                         // +0x30

    void* sub_000000014191BD10();
};

// 0x000000014191BD10
void* Variant14191BD10::sub_000000014191BD10()
{
    if (nKind == 6)
        return pValue;

    if (!g_0000000143BF97F0)
        sub_000000014191AC00();

    return g_0000000143BF97F0;
}
