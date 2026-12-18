// 0x000000014191A050  (D2R-only)
// A variant getter: the stored value (0x28) when the variant holds kind 7 (0x30), else the shared default at
// 0x143BF97F8, built on first use by 0x14191AC00. Same shape as 0x14191A0B0.

extern void* g_0000000143BF97F8;   // 0x0000000143BF97F8

void sub_000000014191AC00();   // 0x000000014191AC00

struct Variant14191A050
{
    unsigned char pad00[0x28];
    void* pValue;                                      // +0x28
    int nKind;                                         // +0x30

    void* sub_000000014191A050();
};

// 0x000000014191A050
void* Variant14191A050::sub_000000014191A050()
{
    if (nKind == 7)
        return pValue;

    if (!g_0000000143BF97F8)
        sub_000000014191AC00();

    return g_0000000143BF97F8;
}
