// A Mersenne Twister draw (624-word state): regenerate the block when the index runs out, return the raw word.
struct sub_0000000140797360_Twister
{
    void* pUnk00;                           // 0x00
    unsigned int* pState;                   // 0x08
    unsigned int nIndex;                    // 0x10
};

// 0x00000001407977C0
void sub_00000001407977C0(unsigned int* pState);

// 0x0000000140797360
unsigned int sub_0000000140797360(sub_0000000140797360_Twister* pThis)
{
    if (pThis->nIndex < 624)
    {
        return pThis->pState[pThis->nIndex++];
    }
    sub_00000001407977C0(pThis->pState);
    unsigned int nValue = pThis->pState[0];
    pThis->nIndex = 1;
    return nValue;
}
