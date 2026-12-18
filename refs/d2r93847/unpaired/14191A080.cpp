// 0x000000014191A080  (D2R-only)
// A variant getter: the stored value (0x18) when the variant holds kind 3 (0x20), else the shared default at
// 0x143BF97E8, built on first use by 0x14191AC00. Same shape as 0x14191A0B0.

extern void* g_0000000143BF97E8;   // 0x0000000143BF97E8

void sub_000000014191AC00();   // 0x000000014191AC00

struct Variant14191A080
{
    unsigned char pad00[0x18];
    void* pValue;                                      // +0x18
    int nKind;                                         // +0x20

    void* sub_000000014191A080();
};

// 0x000000014191A080
void* Variant14191A080::sub_000000014191A080()
{
    if (nKind == 3)
        return pValue;

    if (!g_0000000143BF97E8)
        sub_000000014191AC00();

    return g_0000000143BF97E8;
}
