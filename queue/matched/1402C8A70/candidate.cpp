struct D2Record140311AA0Strc
{
    int nUnknown;                       // 0x00
    int nValue;                         // 0x04
};

// Compares two records by their value at +0x04 (a sort comparator).
// 0x00000001402C8A70
int sub_00000001402C8A70(const D2Record140311AA0Strc* pA, const D2Record140311AA0Strc* pB)
{
    return pA->nValue - pB->nValue;
}
