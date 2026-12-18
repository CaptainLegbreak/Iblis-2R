// 0x000000014191BC80  (D2R-only)
// A variant getter: the stored value (+0x18) when the variant holds kind 1 (+0x20), else the shared default at
// 0x143BF97D8, built on first use by 0x14191AC00. Written from the disassembly.

extern void* g_0000000143BF97D8;   // 0x0000000143BF97D8

void sub_000000014191AC00();   // 0x000000014191AC00

struct Variant14191BC80
{
    unsigned char pad00[0x18];
    void* pValue;                                      // +0x18
    int nKind;                                         // +0x20

    void* sub_000000014191BC80();
};

// 0x000000014191BC80
void* Variant14191BC80::sub_000000014191BC80()
{
    if (nKind == 1)
        return pValue;

    if (!g_0000000143BF97D8)
        sub_000000014191AC00();

    return g_0000000143BF97D8;
}
