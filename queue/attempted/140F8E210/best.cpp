struct D2UnknownStrc
{
    char unk0x00[0x14];
    unsigned short nFlags;                  // 0x14
};

void sub_0000000140F8E4C0(D2UnknownStrc* pThis);   // 0x0000000140F8E4C0

// 0x0000000140F8E210
bool sub_0000000140F8E210(D2UnknownStrc* pThis)
{
    pThis->nFlags &= ~8;
    sub_0000000140F8E4C0(pThis);
    return true;
}
