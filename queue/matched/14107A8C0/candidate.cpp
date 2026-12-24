struct D2InnerStrc
{
    char pad0x000[0x118];
    int nValue;                             // 0x118
    bool bFlag;                             // 0x11C
};

struct D2OuterStrc
{
    char pad0x00[0x28];
    D2InnerStrc* pInner;                    // 0x28
};

struct Owner_1410B7B10
{
    void sub_00000001410B7B10(unsigned int nChannel);   // 0x00000001410B7B10
};
void sub_00000001410B8780(D2InnerStrc* pInner, int nValue);   // 0x00000001410B8780

// 0x000000014107A8C0
void sub_000000014107A8C0(D2OuterStrc* pOuter, int nValue)
{
    D2InnerStrc* pInner = pOuter->pInner;
    bool bFlag = pInner->bFlag;
    pInner->nValue = nValue;
    if (bFlag)
        ((Owner_1410B7B10*)pInner)->sub_00000001410B7B10(nValue);
    else
        sub_00000001410B8780(pInner, nValue);
}
