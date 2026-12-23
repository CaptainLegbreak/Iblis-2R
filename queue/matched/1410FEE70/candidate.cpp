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

struct Owner_14113C150
{
    void sub_000000014113C150(unsigned int nChannel);   // 0x000000014113C150
};
void sub_000000014113CDC0(D2InnerStrc* pInner, int nValue);   // 0x000000014113CDC0

// 0x00000001410FEE70
void sub_00000001410FEE70(D2OuterStrc* pOuter, int nValue)
{
    D2InnerStrc* pInner = pOuter->pInner;
    bool bFlag = pInner->bFlag;
    pInner->nValue = nValue;
    if (bFlag)
        ((Owner_14113C150*)pInner)->sub_000000014113C150(nValue);
    else
        sub_000000014113CDC0(pInner, nValue);
}
