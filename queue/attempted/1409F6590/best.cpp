struct D2UnknownInnerStrc
{
    char unk0x00[0x58];
    bool b58;                               // 0x58
};

struct D2UnknownStrc
{
    char unk0x00[0x38];
    D2UnknownInnerStrc* pInner;             // 0x38
};

void sub_00000001409F3750(D2UnknownInnerStrc* pInner);   // 0x00000001409F3750

// 0x00000001409F6590
void sub_00000001409F6590(D2UnknownStrc* pThis)
{
    D2UnknownInnerStrc* pInner = pThis->pInner;
    sub_00000001409F3750(pInner);
    pInner->b58 = false;
}
