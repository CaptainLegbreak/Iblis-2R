struct D2Record140E3E5C0Strc
{
    void* pUnknown;                     // 0x00
    int nValue;                         // 0x08
};

// Compares two records by their value at +0x08, descending (a sort comparator).
// 0x0000000140E3E5C0
int sub_0000000140E3E5C0(const D2Record140E3E5C0Strc* pA, const D2Record140E3E5C0Strc* pB)
{
    return pB->nValue - pA->nValue;
}
