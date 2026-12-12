struct Range_141013930
{
    void* pFirst;               // 0x00
    void* pSecond;              // 0x08
};

void* sub_00000001410164E0(void* pA, void* pB, void* pC, void* pD, Range_141013930 tRange, void* pE, int nF, void* pG);   // 0x00000001410164E0

// Forwards the call with an empty range.
// 0x0000000141013930
void* sub_0000000141013930(void* pA, void* pB, void* pC, void* pD, void* pE, int nF, void* pG)
{
    return sub_00000001410164E0(pA, pB, pC, pD, Range_141013930(), pE, nF, pG);
}
