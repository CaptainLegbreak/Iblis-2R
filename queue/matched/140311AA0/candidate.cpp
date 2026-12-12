struct D2Record140311AA0Strc
{
    int nUnknown;                       // 0x00
    int nValue;                         // 0x04
};

// Compares two records by their value at +0x04 (a sort comparator).
// 0x0000000140311AA0
int sub_0000000140311AA0(const D2Record140311AA0Strc* pA, const D2Record140311AA0Strc* pB)
{
    return pA->nValue - pB->nValue;
}
