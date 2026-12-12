struct D2UnknownStrc
{
    char unk0x00[0x14];
    unsigned short nFlags;                  // 0x14
};

void sub_0000000140FB6B90(D2UnknownStrc* pThis);   // 0x0000000140FB6B90

// 0x0000000140FB6C50
bool sub_0000000140FB6C50(D2UnknownStrc* pThis)
{
    pThis->nFlags &= ~8;
    sub_0000000140FB6B90(pThis);
    return true;
}
