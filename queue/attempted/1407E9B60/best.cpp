struct D2UnknownStrc
{
    char unk0x00[0x40];
    char t40[1];                            // 0x40
};

void sub_00000001407EED70(void* pMember);   // 0x00000001407EED70

// 0x00000001407E9B60
D2UnknownStrc* sub_00000001407E9B60(D2UnknownStrc* pThis)
{
    sub_00000001407EED70(pThis->t40);
    return pThis;
}
