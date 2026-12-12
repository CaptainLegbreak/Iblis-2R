struct sub_000000014071A940_Inner
{
    void* pUnk00;
    void* pUnk08;                           // 0x08
};

struct sub_000000014071A940_Obj
{
    void* pUnk00;
    sub_000000014071A940_Inner* pInner;     // 0x08
    unsigned char nFlags;                   // 0x10
    char aPad11[7];
    void* pUnk18;                           // 0x18
};

void* sub_0000000140711FE0(int nMode, void* pA, void* pB);              // 0x0000000140711FE0
void* sub_0000000140A6CCA0(sub_000000014071A940_Inner** ppInner, void* p); // 0x0000000140A6CCA0

// 0x000000014071A940
void* sub_000000014071A940(sub_000000014071A940_Obj* pThis, void* pValue)
{
    if (pThis->nFlags & 1)
        pValue = sub_0000000140711FE0(1, pThis->pUnk18, pValue);
    if (pThis->pInner && pThis->pInner->pUnk08)
        return sub_0000000140A6CCA0(&pThis->pInner, pValue);
    return pValue;
}
