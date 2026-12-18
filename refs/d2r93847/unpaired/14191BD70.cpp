// 0x000000014191BD70  (D2R-only)
// A variant getter: the stored value (+0x28) when the variant holds kind 4 (+0x30), else the shared default at
// 0x143BF97E0, built on first use by 0x14191AC00. Written from the disassembly.

extern void* g_0000000143BF97E0;   // 0x0000000143BF97E0

void sub_000000014191AC00();   // 0x000000014191AC00

struct Variant14191BD70
{
    unsigned char pad00[0x28];
    void* pValue;                                      // +0x28
    int nKind;                                         // +0x30

    void* sub_000000014191BD70();
};

// 0x000000014191BD70
void* Variant14191BD70::sub_000000014191BD70()
{
    if (nKind == 4)
        return pValue;

    if (!g_0000000143BF97E0)
        sub_000000014191AC00();

    return g_0000000143BF97E0;
}
