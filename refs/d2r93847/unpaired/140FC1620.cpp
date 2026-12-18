// Fills the result through 0x140FC1580 with the previous slot of the 32-entry ring (index at +0x08); returns it.

struct sub_0000000140FC1620_Ring
{
    void* pUnknown;                                  // +0x00
    int nIndex;                                      // +0x08
};

void sub_0000000140FC1580(sub_0000000140FC1620_Ring* pRing, void* pResult, void* pArg, int nSlot);   // 0x0000000140FC1580

// 0x0000000140FC1620
void* sub_0000000140FC1620(sub_0000000140FC1620_Ring* pRing, void* pResult, void* pArg)
{
    sub_0000000140FC1580(pRing, pResult, pArg, (pRing->nIndex - 1) & 0x1F);
    return pResult;
}
